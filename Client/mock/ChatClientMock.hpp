#ifndef CHATCLIENTMOCK_HPP
#define CHATCLIENTMOCK_HPP

#include <gmock/gmock.h>
#include <ChatClientInterface.hpp>

class ChatClientMock : public ChatClientInterface {
public:
  MOCK_METHOD(bool, serverConnectionSuccess, (), (override));
  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, sendLoop, (), (override));
};

#endif  // CHATCLIENTMOCK_HPP