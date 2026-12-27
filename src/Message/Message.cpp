#include "Message/Message.hpp"
#include <cassert>
#include <cstring>
#include <limits>
#include <memory>

Message::Message(std::span<std::byte> buffer) : buffer{buffer}
{
    assert(buffer.size() >= sizeof(size_type));
    auto size = buffer.size();
    std::memcpy(this->buffer.data(), std::addressof(size), sizeof(size));
}

Message::Message(std::span<std::byte> buffer, size_type size) : buffer{buffer}
{
    assert(size >= sizeof(size_type));
    assert(size <= buffer.size());
    std::memcpy(this->buffer.data(), std::addressof(size), sizeof(size));
}

auto Message::begin() const noexcept -> iterator { return buffer.begin(); }
auto Message::end() const noexcept -> iterator
{
    return begin() + static_cast<difference_type>(size());
}

auto Message::cbegin() const noexcept -> const_iterator
{
    return buffer.cbegin();
}

auto Message::cend() const noexcept -> const_iterator
{
    return cbegin() + static_cast<difference_type>(size());
}

[[nodiscard]] auto Message::size() const noexcept -> size_type
{
    return *std::start_lifetime_as<size_type>(buffer.data());
}

[[nodiscard]] auto Message::data() const noexcept -> pointer
{
    return buffer.data();
}
