add_executable(bench bm_message.cpp)

target_link_libraries(bench 
    PUBLIC
        simplerpc_public
    PRIVATE
        benchmark::benchmark
        benchmark::benchmark_main
        simplerpc_private
        simplerpc_sanitizers
        Message
)