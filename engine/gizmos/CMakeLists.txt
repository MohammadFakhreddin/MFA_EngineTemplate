# mfa::gizmos: immediate-mode debug lines and points (Gizmos::DrawLine, Gizmos::DrawPoint). From Watermill.

add_library(mfa_gizmos STATIC
    Gizmos.hpp
    Gizmos.cpp
    LinePipeline.hpp
    LinePipeline.cpp
    LineRenderer.hpp
    LineRenderer.cpp
    PointPipeline.hpp
    PointPipeline.cpp
    PointRenderer.hpp
    PointRenderer.cpp
)
add_library(mfa::gizmos ALIAS mfa_gizmos)
set_target_properties(mfa_gizmos PROPERTIES FOLDER "mfa")

target_include_directories(mfa_gizmos PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_gizmos PUBLIC
    mfa::render
)

# Shaders of the line and point pipelines, compiled to MFA_ENGINE_ASSET_OUTPUT_DIR (Path::GetEngine).
mfa_add_shaders(mfa_gizmos
    SOURCE_DIR "${MFA_ENGINE_DIR}/assets/engine"
    OUTPUT_DIR "${MFA_ENGINE_ASSET_OUTPUT_DIR}"
    SHADERS
        shaders/line_pipeline/LinePipeline.vert.hlsl
        shaders/line_pipeline/LinePipeline.frag.hlsl
        shaders/point_pipeline/PointPipeline.vert.hlsl
        shaders/point_pipeline/PointPipeline.frag.hlsl
)
