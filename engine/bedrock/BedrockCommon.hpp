#pragma once

#define MFA_VARIABLE1(variable, type, default, pre)             \
protected:                                                      \
type pre##variable = default;                                   \
public:                                                         \
bool Set##variable(type value)                                  \
{                                                               \
    if (pre##variable == value)                                 \
    {                                                           \
        return false;                                           \
    }                                                           \
    pre##variable = value;                                      \
    return true;                                                \
}                                                               \
[[nodiscard]]                                                   \
type Get##variable() const                                      \
{                                                               \
    return pre##variable;                                       \
}                                                               \
protected:                                                      \

#define MFA_VARIABLE2(variable, type, default, onChange, pre)   \
protected:                                                      \
type pre##variable = default;                                   \
public:                                                         \
bool Set##variable(type value)                                  \
{                                                               \
    if (pre##variable == value)                                 \
    {                                                           \
        return false;                                           \
    }                                                           \
    pre##variable = value;                                      \
    onChange();                                                 \
	return true;                                                \
}                                                               \
[[nodiscard]]                                                   \
type Get##variable() const                                      \
{                                                               \
    return pre##variable;                                       \
}                                                               \
protected:                                                      \


#define MFA_VARIABLE3(variable, type, default, onChange, pre)   \
protected:                                                      \
type pre##variable = default;                                   \
public:                                                         \
bool Set##variable(type value)                                  \
{                                                               \
    if (pre##variable == value)                                 \
    {                                                           \
        return false;                                           \
    }                                                           \
    pre##variable = value;                                      \
    onChange();                                                 \
    return true;                                                \
}                                                               \
[[nodiscard]]                                                   \
type const & Get##variable() const                              \
{                                                               \
    return pre##variable;                                       \
}                                                               \
protected:                                                      \


// Like MFA_VARIABLE3, and also calls onGet() before returning the value, so a getter can refresh a lazily computed
// value (for example a collider's size from its transform).
#define MFA_VARIABLE4(variable, type, default, onSet, onGet, pre)   \
protected:                                                          \
type pre##variable = default;                                       \
public:                                                             \
bool Set##variable(type value)                                      \
{                                                                   \
    if (pre##variable == value)                                     \
    {                                                               \
        return false;                                               \
    }                                                               \
    pre##variable = value;                                          \
    onSet();                                                        \
    return true;                                                    \
}                                                                   \
[[nodiscard]]                                                       \
type const & Get##variable()                                        \
{                                                                   \
    onGet();                                                        \
    return pre##variable;                                           \
}                                                                   \
protected:                                                          \


#define MFA_PARALLEL_BLOCK(size)                                                                        \
auto const threadNumber = omp_get_thread_num();                                                         \
auto const threadCount = omp_get_num_threads();                                                         \
int const count = static_cast<int>(std::ceil((double)size / (double)threadCount));                      \
int const start = threadNumber * count;                                                                 \
int const end = std::min<int>(start + count, size);                                                     \


#define MFA_UNIQUE_NAME(base_) MFA_CONCAT(base_, __COUNTER__)

#define MFA_CONCAT__IMPL(x_, y_) x_ ## y_
#define MFA_CONCAT(x_, y_) MFA_CONCAT__IMPL(x_, y_)

#define VALUE(string) #string
#define TO_LITERAL(string) VALUE(string)
