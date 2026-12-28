# mfa::libconfig: stb (image, image write, image resize, truetype), nlohmann json, tinygltf and tinyobjloader.
# LibConfig.cpp holds the single-header implementations.

add_library(mfa_libconfig STATIC
    LibConfig.hpp
    LibConfig.cpp
)
add_library(mfa::libconfig ALIAS mfa_libconfig)
set_target_properties(mfa_libconfig PROPERTIES FOLDER "mfa/libs")

target_include_directories(mfa_libconfig PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/stb_image"
    "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann"
    "${CMAKE_CURRENT_SOURCE_DIR}/tiny_gltf_loader"
    "${CMAKE_CURRENT_SOURCE_DIR}/tiny_obj_loader"
)
