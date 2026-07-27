#ifndef SERVERMOCK_HPP
#define SERVERMOCK_HPP

#include <gmock/gmock.h>
#include <ServerInterface.hpp>

class ServerMock : public ServerInterface {
public:
  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, listClients, (), (const, override));
  MOCK_METHOD(void, kickClient, (const std::string& username), (override));
};

#endif  // SERVERMOCK_HPP