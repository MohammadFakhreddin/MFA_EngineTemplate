# mfa::render: Vulkan device, swap chain, render passes, cameras and the ImGui layer.

add_library(mfa_render STATIC
    RenderBackend.hpp
    RenderBackend.cpp
    LogicalDevice.hpp
    LogicalDevice.cpp
    RenderTypes.hpp
    RenderTypes.cpp
    DescriptorSetSchema.hpp
    DescriptorSetSchema.cpp
    BufferTracker.hpp
    BufferTracker.cpp
    UI.hpp
    UI.cpp
    render_resource/RenderResource.hpp
    render_resource/RenderResource.cpp
    render_resource/DepthRenderResource.hpp
    render_resource/DepthRenderResource.cpp
    render_resource/SwapChainRenderResource.hpp
    render_resource/SwapChainRenderResource.cpp
    render_resource/MSAA_RenderResource.hpp
    render_resource/MSAA_RenderResource.cpp
    render_pass/RenderPass.hpp
    render_pass/RenderPass.cpp
    render_pass/DisplayRenderPass.hpp
    render_pass/DisplayRenderPass.cpp
    camera/PerspectiveCamera.hpp
    camera/PerspectiveCamera.cpp
    camera/ObserverCamera.hpp
    camera/ObserverCamera.cpp
    camera/ArcballCamera.hpp
    camera/ArcballCamera.cpp
    pipeline/IShadingPipeline.hpp
)
add_library(mfa::render ALIAS mfa_render)
set_target_properties(mfa_render PROPERTIES FOLDER "mfa")

target_include_directories(mfa_render PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_render PUBLIC
    mfa::importer
    mfa::assets
    mfa::entity
    mfa::time
    mfa::jobs
    mfa::imgui
    mfa::implot
    SDL2::SDL2-static
    Vulkan::Vulkan
)
