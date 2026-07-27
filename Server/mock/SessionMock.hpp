#ifndef SESSIONMOCK_HPP
#define SESSIONMOCK_HPP

#include <gmock/gmock.h>
#include <SessionInterface.hpp>

class SessionMock : public SessionInterface {
public:
  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, send, (const std::string& msg), (override));
  MOCK_METHOD(void, kick, (), (override));
};


#endif  // SESSIONMOCK_HPP