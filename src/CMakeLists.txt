

add_library(Message Message/Message.cpp)

target_link_libraries(Message
    PUBLIC
        simplerpc_public
    PRIVATE
        simplerpc_private
        simplerpc_sanitizers
)