# mfa::shared: Scene render pass, grid and Blinn-Phong pipelines, mesh helpers.

add_library(mfa_shared STATIC
    SceneRenderPass.cpp
    SceneRenderPass.hpp
    SceneRenderResource.cpp
    SceneRenderResource.hpp
    SceneFrameBuffer.cpp
    SceneFrameBuffer.hpp
    GridPipeline.cpp
    GridPipeline.hpp
    GridRenderer.cpp
    GridRenderer.hpp
    Buffers.cpp
    Buffers.hpp
    ShapeGenerator.cpp
    ShapeGenerator.hpp
    BlinnPhongPipeline.cpp
    BlinnPhongPipeline.hpp
    MeshUtils.cpp
    MeshUtils.hpp
)
add_library(mfa::shared ALIAS mfa_shared)
set_target_properties(mfa_shared PROPERTIES FOLDER "mfa")

target_include_directories(mfa_shared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_shared PUBLIC
    mfa::render
)

# Shaders of the grid and Blinn-Phong pipelines, compiled to MFA_ENGINE_ASSET_OUTPUT_DIR (Path::GetEngine).
mfa_add_shaders(mfa_shared
    SOURCE_DIR "${MFA_ENGINE_DIR}/assets/engine"
    OUTPUT_DIR "${MFA_ENGINE_ASSET_OUTPUT_DIR}"
    SHADERS
        shaders/grid_pipeline/GridPipeline.vert.hlsl
        shaders/grid_pipeline/GridPipeline.frag.hlsl
        shaders/blinn_phong_pipeline/blinn_phong_pipeline.vert
        shaders/blinn_phong_pipeline/blinn_phong_pipeline.frag
)
