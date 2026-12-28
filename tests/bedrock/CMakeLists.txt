add_executable(BedrockTests BedrockTests.cpp)
set_target_properties(BedrockTests PROPERTIES FOLDER "tests")
target_link_libraries(BedrockTests PRIVATE mfa::bedrock)
add_test(NAME BedrockTests COMMAND BedrockTests)
