#include "Message/Message.hpp"
#include <cassert>
#include <cstring>
#include <limits>

Message::Message(std::span<std::byte> buffer) : buffer{buffer}
{
    assert(buffer.size() >= sizeof(size_type));
    assert(buffer.size() <= std::numeric_limits<wire_size_type>::max());
    const auto tmp = static_cast<wire_size_type>(buffer.size());
    std::memcpy(this->buffer.data(), std::addressof(tmp), sizeof(tmp));
}

Message::Message(std::span<std::byte> buffer, wire_size_type size)
    : buffer{buffer}
{
    assert(size >= sizeof(wire_size_type));
    assert(static_cast<wire_size_type>(size) <= buffer.size());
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
    wire_size_type buff{};
    std::memcpy(&buff, buffer.data(), sizeof(buff));
    return static_cast<size_type>(buff);
}

[[nodiscard]] auto Message::data() const noexcept -> pointer
{
    return buffer.data();
}