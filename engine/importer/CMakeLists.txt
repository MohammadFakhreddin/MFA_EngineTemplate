# mfa::importer: Loads shaders, textures, glTF and OBJ files into assets.

add_library(mfa_importer STATIC
    ImportShader.hpp
    ImportShader.cpp
    ImportTexture.hpp
    ImportTexture.cpp
    ImportGLTF.hpp
    ImportGLTF.cpp
    ImportObj.hpp
    ImportObj.cpp
    JsonUtils.hpp
)
add_library(mfa::importer ALIAS mfa_importer)
set_target_properties(mfa_importer PROPERTIES FOLDER "mfa")

target_include_directories(mfa_importer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_importer PUBLIC
    mfa::assets
    mfa::libconfig
    Vulkan::Vulkan
)
