# mfa::time: Frame timing.

add_library(mfa_time STATIC
    Time.hpp
    Time.cpp
)
add_library(mfa::time ALIAS mfa_time)
set_target_properties(mfa_time PROPERTIES FOLDER "mfa")

target_include_directories(mfa_time PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_time PUBLIC
    mfa::bedrock
    mfa::jobs
    SDL2::SDL2-static
)
