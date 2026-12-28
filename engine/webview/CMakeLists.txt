# mfa::webview: HTML/CSS user interface rendered with litehtml.

add_library(mfa_webview STATIC
    WebViewContainer.hpp
    WebViewContainer.cpp
    renderer/TextOverlayPipeline.cpp
    renderer/TextOverlayPipeline.hpp
    renderer/SolidFillPipeline.cpp
    renderer/SolidFillPipeline.hpp
    renderer/ImagePipeline.cpp
    renderer/ImagePipeline.hpp
    renderer/BorderPipeline.cpp
    renderer/BorderPipeline.hpp
    renderer/CustomFontRenderer.hpp
    renderer/CustomFontRenderer.cpp
    renderer/SolidFillRenderer.hpp
    renderer/SolidFillRenderer.cpp
    renderer/ImageRenderer.cpp
    renderer/ImageRenderer.hpp
    renderer/BorderRenderer.cpp
    renderer/BorderRenderer.hpp
)
add_library(mfa::webview ALIAS mfa_webview)
set_target_properties(mfa_webview PROPERTIES FOLDER "mfa")

target_include_directories(mfa_webview PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_webview PUBLIC
    mfa::render
    litehtml
)

# Shaders of the webview pipelines, compiled to MFA_ENGINE_ASSET_OUTPUT_DIR (Path::GetEngine).
mfa_add_shaders(mfa_webview
    SOURCE_DIR "${MFA_ENGINE_DIR}/assets/engine"
    OUTPUT_DIR "${MFA_ENGINE_ASSET_OUTPUT_DIR}"
    SHADERS
        shaders/text_overlay_pipeline/TextOverlay.vert.hlsl
        shaders/text_overlay_pipeline/TextOverlay.frag.hlsl
        shaders/solid_fill_pipeline/SolidFillPipeline.vert.hlsl
        shaders/solid_fill_pipeline/SolidFillPipeline.frag.hlsl
        shaders/image_pipeline/ImagePipeline.vert.hlsl
        shaders/image_pipeline/ImagePipeline.frag.hlsl
        shaders/border_pipeline/BorderPipeline.vert.hlsl
        shaders/border_pipeline/BorderPipeline.frag.hlsl
)
