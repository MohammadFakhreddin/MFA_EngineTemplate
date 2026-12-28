# Compiles shaders to SPIR-V at build time with glslc (from the Vulkan SDK or shaderc).
#
#   mfa_add_shaders(<target>
#       SOURCE_DIR <folder the shader paths are relative to>
#       OUTPUT_DIR <folder the .spv files are written to>
#       SHADERS    <relative paths: GLSL like a/b.vert, or HLSL like a/b.vert.hlsl>)
#
# Each shader becomes OUTPUT_DIR/<path without a trailing .hlsl>.spv, so a/b.vert.hlsl -> a/b.vert.spv and
# a/b.frag -> a/b.frag.spv. The stage comes from the extension (vert, frag, comp, geom, tesc, tese).
# <target> depends on the compiled shaders, so they are rebuilt whenever a source (or an #include) changes.

find_program(MFA_GLSLC glslc
    HINTS "$ENV{VULKAN_SDK}/bin" "$ENV{VULKAN_SDK}/Bin"
    DOC "glslc shader compiler (Vulkan SDK or shaderc)")

function(mfa_add_shaders target)
    cmake_parse_arguments(ARG "" "SOURCE_DIR;OUTPUT_DIR" "SHADERS" ${ARGN})
    if(NOT MFA_GLSLC)
        message(FATAL_ERROR "${target} needs glslc to compile its shaders. Install the Vulkan SDK, or shaderc "
            "(for example 'sudo apt install glslc'), or set MFA_GLSLC to the glslc executable.")
    endif()

    set(outputs "")
    foreach(shader IN LISTS ARG_SHADERS)
        set(source "${ARG_SOURCE_DIR}/${shader}")
        string(REGEX REPLACE "\\.hlsl$" "" output_name "${shader}")
        set(output "${ARG_OUTPUT_DIR}/${output_name}.spv")
        get_filename_component(output_folder "${output}" DIRECTORY)

        if(NOT output_name MATCHES "\\.(vert|frag|comp|geom|tesc|tese)$")
            message(FATAL_ERROR "Can't tell the stage of ${shader}: name it <name>.<stage> or <name>.<stage>.hlsl")
        endif()
        set(stage "${CMAKE_MATCH_1}")

        add_custom_command(
            OUTPUT "${output}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${output_folder}"
            COMMAND "${MFA_GLSLC}" -g "-fshader-stage=${stage}" -std=450core
                    -MD -MF "${output}.d" "${source}" -o "${output}"
            DEPENDS "${source}"
            DEPFILE "${output}.d"
            COMMENT "Compiling shader ${shader}"
            VERBATIM)
        list(APPEND outputs "${output}")
    endforeach()

    add_custom_target(${target}_shaders DEPENDS ${outputs})
    set_target_properties(${target}_shaders PROPERTIES FOLDER "mfa/shaders")
    add_dependencies(${target} ${target}_shaders)
endfunction()
