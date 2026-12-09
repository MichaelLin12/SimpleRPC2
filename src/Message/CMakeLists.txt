add_library(Message STATIC Message.cpp)

target_link_libraries(Message
    PUBLIC
        simplerpc_public
    PRIVATE
        simplerpc_private
        simplerpc_sanitizers
)