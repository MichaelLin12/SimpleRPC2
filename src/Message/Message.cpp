#include "Message/Message.hpp"
#include <cassert>
#include <cstring>
#include <memory>

Message::Message(std::span<std::byte> buffer) : buffer{buffer}
{
    assert(buffer.size() >= sizeof(size_type));
    const auto tmp = buffer.size();
    std::memcpy(this->buffer.data(), std::addressof(tmp), sizeof(tmp));
}

Message::Message(std::span<std::byte> buffer, std::size_t size) : buffer{buffer}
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
    size_type res{};
    std::memcpy(std::addressof(res), this->buffer.data(), sizeof(res));
    return res;
}

[[nodiscard]] auto Message::data() const noexcept -> pointer
{
    return buffer.data();
}