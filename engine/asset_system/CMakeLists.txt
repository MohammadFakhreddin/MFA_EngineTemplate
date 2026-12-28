# mfa::assets: CPU-side assets: shaders, textures, glTF meshes and models.

add_library(mfa_assets STATIC
    AssetShader.hpp
    AssetShader.cpp
    AssetTexture.hpp
    AssetTexture.cpp
    AssetGLTF_Mesh.hpp
    AssetGLTF_Mesh.cpp
    AssetGLTF_Model.hpp
    AssetGLTF_Model.cpp
)
add_library(mfa::assets ALIAS mfa_assets)
set_target_properties(mfa_assets PROPERTIES FOLDER "mfa")

target_include_directories(mfa_assets PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_assets PUBLIC
    mfa::bedrock
    mfa::entity
    Vulkan::Headers
)
