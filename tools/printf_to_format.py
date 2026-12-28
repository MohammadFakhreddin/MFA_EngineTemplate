#!/usr/bin/env python3
"""Converts printf-style MFA logging and string macros to C++23 std::format syntax.

    MFA_LOG_INFO("Loaded %s in %.2f ms", name.c_str(), ms)   ->  MFA_LOG_INFO("Loaded {} in {:.2f} ms", name, ms)
    MFA_STRING(text, "%d items", count)                       ->  text = mfa::String::Format("{} items", count)
    MFA_APPEND(text, "%d items", count)                       ->  mfa::String::Append(text, "{} items", count)
    MFA_CRASH(message)                 (a non-literal)        ->  MFA_CRASH("{}", message)

Handles MFA_LOG_DEBUG/INFO/WARN/ERROR, MFA_CRASH, MFA_NOT_IMPLEMENTED_YET (unchanged), MFA_STRING and MFA_APPEND.
Literal braces are escaped ({ -> {{), %% becomes %, and a trailing .c_str() is dropped from arguments.

The compiler checks every converted format string, so anything this script gets wrong fails to build. Expect to
fix by hand: enums (cast them, or format their underlying value), non-void pointers for %p (cast to void const *),
and printf-only tricks such as %*d.

Usage: printf_to_format.py [--dry-run] <file or folder> ...   (folders are searched for .cpp/.hpp/.h/.inl)
"""

import argparse
import pathlib
import re
import sys

LOG_MACROS = ("MFA_LOG_DEBUG", "MFA_LOG_INFO", "MFA_LOG_WARN", "MFA_LOG_ERROR", "MFA_CRASH")
STRING_MACROS = ("MFA_STRING", "MFA_APPEND")
MACRO_RE = re.compile(r"\b(" + "|".join(LOG_MACROS + STRING_MACROS) + r")\s*\(")

SPEC_RE = re.compile(
    r"%(?P<flags>[-+ #0]*)(?P<width>\d+|\*)?(?:\.(?P<prec>\d+|\*))?"
    r"(?P<len>hh|h|ll|l|L|z|j|t|I64|I32)?(?P<conv>[diouxXeEfFgGaAcsp%])")


class ConversionError(Exception):
    pass


def find_call_end(text, open_paren):
    """Index of the ')' that closes the '(' at open_paren, skipping strings, chars and comments."""
    depth = 0
    i = open_paren
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i = skip_literal(text, i)
            continue
        if text.startswith("//", i):
            i = text.index("\n", i)
            continue
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    raise ConversionError("unbalanced parentheses")


def skip_literal(text, start):
    quote = text[start]
    i = start + 1
    while text[i] != quote:
        i += 2 if text[i] == "\\" else 1
    return i + 1


def split_args(inner):
    """Splits a macro's argument text at top-level commas."""
    args, depth, current, i = [], 0, [], 0
    while i < len(inner):
        c = inner[i]
        if c in "\"'":
            end = skip_literal(inner, i)
            current.append(inner[i:end])
            i = end
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == "," and depth == 0:
            args.append("".join(current))
            current = []
        else:
            current.append(c)
        i += 1
    args.append("".join(current))
    return args


STRING_LITERALS_RE = re.compile(r'^(\s*(?:u8|u|U|L)?"(?:[^"\\]|\\.)*"\s*)+$', re.S)
ONE_LITERAL_RE = re.compile(r'((?:u8|u|U|L)?)"((?:[^"\\]|\\.)*)"', re.S)


def convert_spec(match):
    conv = match.group("conv")
    if conv == "%":
        return "%"
    flags = match.group("flags") or ""
    width = match.group("width") or ""
    prec = match.group("prec")
    if width == "*" or prec == "*":
        raise ConversionError(f"'{match.group(0)}' takes its width from an argument; convert it by hand")
    spec = ""
    if "-" in flags:
        spec += "<"
    for flag in "+ #":
        if flag in flags:
            spec += flag
    if "0" in flags and "-" not in flags:
        spec += "0"
    spec += width
    if prec is not None:
        spec += "." + prec
    spec += {"o": "o", "x": "x", "X": "X", "e": "e", "E": "E", "f": "f", "F": "F", "a": "a", "A": "A",
             "c": "c", "p": "p"}.get(conv, "")
    return "{:" + spec + "}" if spec else "{}"


def convert_format(literal_text):
    """Converts the body of a string literal from printf to std::format syntax."""
    out, i = [], 0
    while i < len(literal_text):
        c = literal_text[i]
        if c == "\\":
            out.append(literal_text[i:i + 2])
            i += 2
        elif c == "{":
            out.append("{{")
            i += 1
        elif c == "}":
            out.append("}}")
            i += 1
        elif c == "%":
            m = SPEC_RE.match(literal_text, i)
            if not m:
                raise ConversionError(f"unknown printf specifier near '{literal_text[i:i + 6]}'")
            out.append(convert_spec(m))
            i = m.end()
        else:
            out.append(c)
            i += 1
    return "".join(out)


def convert_format_expr(expr):
    """Returns (new format expression, True) for a literal, or (None, False) for anything else."""
    if not STRING_LITERALS_RE.match(expr):
        return None, False
    return ONE_LITERAL_RE.sub(lambda m: f'{m.group(1)}"{convert_format(m.group(2))}"', expr), True


def clean_arg(arg):
    stripped = arg.rstrip()
    if stripped.endswith(".c_str()"):
        return stripped[: -len(".c_str()")] + arg[len(stripped):]
    return arg


def convert_call(name, args):
    if name in LOG_MACROS:
        fmt, rest = args[0], args[1:]
    else:
        if len(args) < 2:
            raise ConversionError(f"{name} needs a variable and a format")
        variable, fmt, rest = args[0].strip(), args[1], args[2:]
    new_fmt, is_literal = convert_format_expr(fmt)
    if not is_literal:
        if rest:
            raise ConversionError("the format is not a string literal")
        new_fmt, rest = ' "{}"', [" " + fmt.strip()]
    rest = [clean_arg(a) for a in rest]
    if name in LOG_MACROS:
        return f"{name}(" + ",".join([new_fmt] + rest) + ")"
    joined = ",".join([new_fmt.lstrip()] + rest)
    if name == "MFA_STRING":
        return f"{variable} = mfa::String::Format({joined})"
    return f"mfa::String::Append({variable}, {joined})"


def convert_text(text, path):
    out, pos, count, problems = [], 0, 0, []
    for match in MACRO_RE.finditer(text):
        if match.start() < pos:
            continue
        line_start = text.rfind("\n", 0, match.start()) + 1
        line = text[line_start:match.start()]
        if line.lstrip().startswith("#define") or "//" in line:
            continue
        name = match.group(1)
        open_paren = match.end() - 1
        try:
            close = find_call_end(text, open_paren)
            args = split_args(text[open_paren + 1:close])
            replacement = convert_call(name, args)
        except ConversionError as error:
            lineno = text.count("\n", 0, match.start()) + 1
            problems.append(f"{path}:{lineno}: {name}: {error}")
            continue
        out.append(text[pos:match.start()])
        out.append(replacement)
        pos = close + 1
        count += 1
    out.append(text[pos:])
    return "".join(out), count, problems


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("paths", nargs="+", type=pathlib.Path)
    parser.add_argument("--dry-run", action="store_true", help="report what would change without writing")
    options = parser.parse_args()

    files = []
    for path in options.paths:
        if path.is_dir():
            files += [p for p in sorted(path.rglob("*")) if p.suffix in (".cpp", ".hpp", ".h", ".inl")]
        else:
            files.append(path)

    total, all_problems = 0, []
    for path in files:
        text = path.read_text(encoding="utf-8", errors="surrogateescape")
        new_text, count, problems = convert_text(text, path)
        all_problems += problems
        if count:
            total += count
            print(f"{path}: {count} call(s)")
            if not options.dry_run:
                path.write_text(new_text, encoding="utf-8", errors="surrogateescape")
    print(f"converted {total} call(s)")
    for problem in all_problems:
        print("CHECK BY HAND:", problem, file=sys.stderr)
    return 1 if all_problems else 0


if __name__ == "__main__":
    sys.exit(main())
