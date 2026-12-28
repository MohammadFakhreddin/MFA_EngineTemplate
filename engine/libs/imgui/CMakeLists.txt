# mfa::imgui: Dear ImGui with its SDL2 and Vulkan backends, plus imgui_stdlib.

add_library(mfa_imgui STATIC
    imconfig.h
    imgui.h
    imgui.cpp
    imgui_demo.cpp
    imgui_draw.cpp
    imgui_internal.h
    imgui_tables.cpp
    imgui_widgets.cpp
    imgui_stdlib.h
    imgui_stdlib.cpp
    imstb_rectpack.h
    imstb_textedit.h
    imstb_truetype.h
    imgui_impl_vulkan.h
    imgui_impl_vulkan.cpp
    imgui_impl_sdl.h
    imgui_impl_sdl.cpp
)
add_library(mfa::imgui ALIAS mfa_imgui)
set_target_properties(mfa_imgui PROPERTIES FOLDER "mfa/libs")

target_include_directories(mfa_imgui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_imgui PUBLIC SDL2::SDL2-static Vulkan::Headers)
