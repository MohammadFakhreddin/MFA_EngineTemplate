# mfa::sound: loads and plays sound effects (Mix_Chunk) and music (Mix_Music) with SDL2_mixer. From CrazyTankGame.

add_library(mfa_sound STATIC
    SoundSystem.hpp
    SoundSystem.cpp
)
add_library(mfa::sound ALIAS mfa_sound)
set_target_properties(mfa_sound PROPERTIES FOLDER "mfa")

target_include_directories(mfa_sound PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_sound PUBLIC
    mfa::bedrock
    SDL2_mixer
    SDL2::SDL2-static
)
