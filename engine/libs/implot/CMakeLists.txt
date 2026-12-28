# mfa::implot: plotting widgets for ImGui.

add_library(mfa_implot STATIC
    implot.h
    implot.cpp
    implot_internal.h
    implot_items.cpp
    implot_demo.cpp
)
add_library(mfa::implot ALIAS mfa_implot)
set_target_properties(mfa_implot PROPERTIES FOLDER "mfa/libs")

target_include_directories(mfa_implot PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_implot PUBLIC mfa::imgui)
