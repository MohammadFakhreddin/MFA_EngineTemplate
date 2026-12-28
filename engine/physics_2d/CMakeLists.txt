# mfa::physics2d: 2D rigid bodies with AABB colliders, collision callbacks and gizmo debug drawing. From Watermill.

add_library(mfa_physics2d STATIC
    Physics2D.hpp
    Physics2D.cpp
    AABB2D.hpp
    AABB2D.cpp
    PhysicsBody.hpp
    PhysicsBody.cpp
    Collider2d.hpp
    Collider2d.cpp
    AABB_Collider.hpp
    AABB_Collider.cpp
)
add_library(mfa::physics2d ALIAS mfa_physics2d)
set_target_properties(mfa_physics2d PROPERTIES FOLDER "mfa")

target_include_directories(mfa_physics2d PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_physics2d PUBLIC
    mfa::gizmos
    mfa::entity
)
