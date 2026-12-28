# mfa::bedrock: Logging, asserts, paths, files, math and other basics. Depends only on glm.

add_library(mfa_bedrock STATIC
    BedrockAssert.hpp
    BedrockCommon.hpp
    BedrockLog.hpp
    BedrockLog.cpp
    BedrockPlatforms.hpp
    BedrockString.hpp
    BedrockString.cpp
    BedrockSignal.hpp
    BedrockSignalTypes.hpp
    BedrockMemory.hpp
    BedrockFile.hpp
    BedrockFile.cpp
    BedrockPath.hpp
    BedrockPath.cpp
    BedrockMath.hpp
    BedrockMath.cpp
    BedrockRotation.hpp
    BedrockRotation.cpp
    BedrockDeffer.hpp
    BedrockDeffer.cpp
)
add_library(mfa::bedrock ALIAS mfa_bedrock)
set_target_properties(mfa_bedrock PROPERTIES FOLDER "mfa")

target_include_directories(mfa_bedrock PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_bedrock PUBLIC
    glm
)

# C++23 and the debug macros travel to everything that links the engine.
target_compile_features(mfa_bedrock PUBLIC cxx_std_23)
# BedrockPlatforms.hpp turns _DEBUG into MFA_DEBUG (asserts, debug logs, validation layers).
target_compile_definitions(mfa_bedrock PUBLIC $<$<CONFIG:Debug>:_DEBUG>)
# mfa::Path: the project's assets (Path::Get) and the engine's compiled assets (Path::GetEngine).
# ./asset_dir.txt and ./engine_asset_dir.txt next to the executable override them at run time.
target_compile_definitions(mfa_bedrock PRIVATE
    "ASSET_DIR=${MFA_ASSET_DIR}"
    "MFA_ENGINE_ASSET_DIR=${MFA_ENGINE_ASSET_OUTPUT_DIR}"
)
