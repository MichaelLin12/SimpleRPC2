
add_executable(test_message test_message.cpp)

target_link_libraries(test_message 
    PUBLIC
        simplerpc_public
    PRIVATE
        simplerpc_private
        simplerpc_sanitizers
        GTest::gtest_main
        Message

)

include(GoogleTest)
gtest_discover_tests(test_message)