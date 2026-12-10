#include "Message/Message.hpp"
#include <algorithm>
#include <array>
#include <gtest/gtest.h>
#include <iostream>

class MessageTest : public testing::Test
{
protected:
    alignas(std::size_t) std::array<std::byte, 1024> buffer{};
};

TEST_F(MessageTest, AlignedSizeIsBuffer)
{
    Message m1{std::span<std::byte>{buffer}};
    EXPECT_EQ(m1.size(), 1024);
}

TEST_F(MessageTest, AlignedSizeIsLessThanBuffer)
{
    Message m1{std::span<std::byte>{buffer}, 512};
    EXPECT_EQ(m1.size(), 512);
}

TEST_F(MessageTest, Ranges)
{
    Message m1{std::span<std::byte>{buffer}, 1024};
    auto print = [](const auto& n)
    { std::cout << ' ' << std::to_integer<int>(n); };
    std::ranges::for_each(m1, print);
    std::ranges::fill(m1, std::byte{});
    std::ranges::sort(m1);
    SUCCEED();
}