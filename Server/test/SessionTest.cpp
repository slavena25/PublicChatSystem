#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <SessionMock.hpp>

#include <memory>

using ::testing::_;
using ::testing::Return;
using ::testing::InSequence;

class SessionMockTest : public ::testing::Test {
public:
    std::unique_ptr<SessionMock> sessionPtr = nullptr;

protected:
    void SetUp() override {
        Test::SetUp();
        sessionPtr = std::make_unique<SessionMock>();
    }

    void TearDown() override {
        sessionPtr.reset();
        Test::TearDown();
    }

    SessionInterface& iface() { return *sessionPtr; };
};

TEST_F(SessionMockTest, StartIsInvoked) {
    EXPECT_CALL(*sessionPtr, start()).Times(1);
    iface().start();
}

TEST_F(SessionMockTest, SendIsInvoked) {
    EXPECT_CALL(*sessionPtr, send(_)).Times(1);
    iface().send("test");
}

TEST_F(SessionMockTest, KickIsInvoked) {
    EXPECT_CALL(*sessionPtr, kick()).Times(1);
    iface().kick();
}
