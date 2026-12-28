# EmptyApp: the smallest engine application, used as the starting point for new examples.

add_executable(EmptyApp
    EmptyAppMain.cpp
    EmptyApp.cpp
    EmptyApp.hpp
)
set_target_properties(EmptyApp PROPERTIES FOLDER "examples")
target_link_libraries(EmptyApp PRIVATE mfa::render mfa::shared mfa::webview)
