#ifndef SERVECONSOLEMOCK_HPP
#define SERVECONSOLEMOCK_HPP

#include <gmock/gmock.h>
#include <ServerConsoleInterface.hpp>

class ServerConsoleMock : public ServerConsoleInterface {
public:
  MOCK_METHOD(void, run, (), (override));
};

#endif  // SERVECONSOLEMOCK_HPP