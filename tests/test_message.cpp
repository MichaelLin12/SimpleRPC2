#include "Message/Message.hpp"
#include <array>
#include <gtest/gtest.h>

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
