#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ChatClientMock.hpp>

#include <memory>

using ::testing::Return;
using ::testing::InSequence;

class ChatClientMockTest : public ::testing::Test {
public:
    std::unique_ptr<ChatClientMock> clientPtr = nullptr;

protected:
    void SetUp() override {
        Test::SetUp();
        clientPtr = std::make_unique<ChatClientMock>();
    }

    void TearDown() override {
        clientPtr.reset();
        Test::TearDown();
    }

    ChatClientInterface& iface() { return *clientPtr; }
};

// -----------------------------------------------------------------------
// serverConnectionSuccess()
// -----------------------------------------------------------------------

TEST_F(ChatClientMockTest, ServerConnectionSuccessReturnsConfiguredTrue)
{
    EXPECT_CALL(*clientPtr, serverConnectionSuccess())
        .WillOnce(Return(true));

    EXPECT_TRUE(iface().serverConnectionSuccess());
}

TEST_F(ChatClientMockTest, ServerConnectionSuccessReturnsConfiguredFalse)
{
    EXPECT_CALL(*clientPtr, serverConnectionSuccess())
        .WillOnce(Return(false));

    EXPECT_FALSE(iface().serverConnectionSuccess());
}

// -----------------------------------------------------------------------
// start()
// -----------------------------------------------------------------------

TEST_F(ChatClientMockTest, StartIsInvokedExactlyOnce)
{
    EXPECT_CALL(*clientPtr, start()).Times(1);

    iface().start();
}

// -----------------------------------------------------------------------
// sendLoop()
// -----------------------------------------------------------------------

TEST_F(ChatClientMockTest, SendLoopIsInvokedExactlyOnce)
{
    EXPECT_CALL(*clientPtr, sendLoop()).Times(1);

    iface().sendLoop();
}

TEST_F(ChatClientMockTest, SendLoopCanBeInvokedMultipleTimes)
{
    EXPECT_CALL(*clientPtr, sendLoop()).Times(2);

    iface().sendLoop();
    iface().sendLoop();
}

// -----------------------------------------------------------------------
// Interaction order
// -----------------------------------------------------------------------

TEST_F(ChatClientMockTest, StartIsCalledBeforeSendLoop)
{
    {
        InSequence seq;
        EXPECT_CALL(*clientPtr, start()).Times(1);
        EXPECT_CALL(*clientPtr, sendLoop()).Times(1);
    }

    iface().start();
    iface().sendLoop();
}
