#pragma once
#include <bit>
#include <cstddef>
#include <ranges>
#include <span>

static_assert(std::endian::native == std::endian::little,
              "SimpleRPC requires a little-endian architecture.");

/**
 * @brief Non-owning view of a contiguous sequence of bytes.
 *
 * @details Compatible with C++ standard library ranges, views,
 * and algorithms. Existing elements may be modified, but insertion, removal,
 * and resizing operations are not supported. Supports in-place object lifetime
 * initiation through std::start_lifetime_as.
 *
 * @warning The underlying buffer must outlive this object.
 * @warning The caller is responsible for ensuring that storage
 * used for typed object access satisfies the alignment
 * requirements of the corresponding object types.
 *
 * @note Assumes a little-endian execution environment.
 * @note Typed object representations must be ABI-compatible
 * between communicating endpoints.
 * @see std::span
 * @see std::start_lifetime_as
 */
class Message : public std::ranges::view_interface<Message>
{
public:
    using value_type = std::span<std::byte>::value_type;
    using difference_type = std::span<std::byte>::difference_type;
    using size_type = std::span<std::byte>::size_type;
    using reference = std::span<std::byte>::reference;
    using const_reference = std::span<std::byte>::const_reference;
    using pointer = std::span<std::byte>::pointer;
    using const_pointer = std::span<std::byte>::const_pointer;
    using iterator = std::span<std::byte>::iterator;
    using const_iterator = std::span<std::byte>::const_iterator;

    /**
     * @brief Constructs a message from a preallocated buffer.
     * @post message size equals buffer size
     * @param buffer preallocated buffer of bytes
     * @pre size >= buffer.size()
     */
    explicit Message(std::span<std::byte> buffer);

    /**
     * @brief Constructs a message from a preallocated buffer.
     * @param buffer preallocated buffer of bytes
     * @param size message size(header + payload)
     * @pre size <= buffer.size()
     * @pre size >= buffer.size()
     */
    explicit Message(std::span<std::byte> buffer, std::size_t size);

    /**
     * @brief Copy constructs a message.
     * @param other Message to copy.
     * @post Both messages reference the same underlying buffer.
     */
    Message(const Message& other) = default;

    /**
     * @brief Move constructs a message.
     * @param other Message to move.
     */
    Message(Message&& other) noexcept = default;

    /**
     * @brief Destroys the message without deallocating the underlying buffer.
     */
    ~Message() = default;

    /**
     * @brief Copy assigns a message.
     * @param other Message to copy.
     * @return Reference to this message.
     * @post Both messages reference the same underlying buffer.
     */
    auto operator=(const Message& other) -> Message& = default;

    /**
     * @brief Move assigns a message.
     * @param other Message to move.
     * @return Reference to this message.
     */
    auto operator=(Message&& other) noexcept -> Message& = default;

    auto begin() const noexcept -> iterator;
    auto end() const noexcept -> iterator;

    auto cbegin() const noexcept -> const_iterator;
    auto cend() const noexcept -> const_iterator;

    /**
     * @brief returns the size of the header + payload
     * @return size of the message
     */
    [[nodiscard]] auto size() const noexcept -> size_type;

    /**
     * @return pointer to underlying data
     */
    [[nodiscard]] auto data() const noexcept -> pointer;

private:
    std::span<std::byte> buffer;
};

template <>
inline constexpr bool std::ranges::enable_borrowed_range<Message> = true;

static_assert(std::ranges::range<Message>);
static_assert(std::ranges::bidirectional_range<Message>);
static_assert(std::ranges::forward_range<Message>);
static_assert(std::ranges::borrowed_range<Message>);
static_assert(std::ranges::common_range<Message>);
static_assert(std::ranges::contiguous_range<Message>);
static_assert(std::ranges::input_range<Message>);
static_assert(std::ranges::output_range<Message, std::byte>);
static_assert(std::ranges::random_access_range<Message>);
static_assert(std::ranges::sized_range<Message>);
static_assert(std::ranges::view<Message>);

static_assert(std::input_or_output_iterator<Message::iterator>);
static_assert(std::input_iterator<Message::iterator>);
static_assert(std::output_iterator<Message::iterator, std::byte>);
static_assert(std::forward_iterator<Message::iterator>);
static_assert(std::bidirectional_iterator<Message::iterator>);
static_assert(std::random_access_iterator<Message::iterator>);
static_assert(std::contiguous_iterator<Message::iterator>);

static_assert(std::input_or_output_iterator<Message::const_iterator>);
static_assert(std::input_iterator<Message::const_iterator>);
static_assert(std::forward_iterator<Message::const_iterator>);
static_assert(std::bidirectional_iterator<Message::const_iterator>);
static_assert(std::random_access_iterator<Message::const_iterator>);
static_assert(std::contiguous_iterator<Message::const_iterator>);

static_assert(!std::output_iterator<Message::const_iterator, std::byte>);