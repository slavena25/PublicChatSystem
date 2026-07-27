#ifndef CLIENTREGISTRYMOCK_HPP
#define CLIENTREGISTRYMOCK_HPP

#include <gmock/gmock.h>
#include <ClientRegistryInterface.hpp>

class ClientRegistryMock : public ClientRegistryInterface {
public:
  MOCK_METHOD(bool, add, (const std::string& username, const std::string& ipAddress, std::shared_ptr<Session> session), (override));
  MOCK_METHOD(void, remove, (const std::string& username), (override));
  MOCK_METHOD(bool, exists, (const std::string& username), (const, override));
  MOCK_METHOD(void, broadcast, (const std::string& msg, const std::string& excludeUser), (override));
  MOCK_METHOD(std::vector<ClientInfo>, list, (), (const, override)); 
  MOCK_METHOD(std::shared_ptr<Session>, find, (const std::string& username), (const, override));
  MOCK_METHOD(std::size_t, count, (), (const, override));
};

#endif  // CLIENTREGISTRYMOCK_HPP