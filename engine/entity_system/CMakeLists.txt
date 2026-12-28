# mfa::entity: Transform hierarchy.

add_library(mfa_entity STATIC
    Transform.hpp
    Transform.cpp
)
add_library(mfa::entity ALIAS mfa_entity)
set_target_properties(mfa_entity PROPERTIES FOLDER "mfa")

target_include_directories(mfa_entity PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_entity PUBLIC
    mfa::bedrock
    mfa::imgui
)
