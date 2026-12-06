#include "Message/Message.hpp"

Message::Message(std::span<std::byte> buffer) : buffer{buffer} {}

Message::Message(std::span<std::byte> buffer, std::size_t size) {}