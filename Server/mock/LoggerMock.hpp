#ifndef LOGGERMOCK_HPP
#define LOGGERMOCK_HPP

#include <gmock/gmock.h>
#include <LoggerInterface.hpp>

class LoggerMock : public LoggerInterface {
public:
  MOCK_METHOD(void, logJoin, (const std::string& username, const std::string& ipAddress), (override));
  MOCK_METHOD(void, logLeave, (const std::string& username), (override));
  MOCK_METHOD(void, logMessage, (const std::string& username, const std::string& msg), (override));
  MOCK_METHOD(void, logKick, (const std::string& username), (override));
  MOCK_METHOD(void, logTimeout, (const std::string& username), (override));
};

#endif  // LOGGERMOCK_HPP