#include <gtest/gtest.h>
#include <ServerConsole.hpp>
#include <ServerMock.hpp>

#include <asio.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ServerConsole.hpp>
#include "ServerMock.hpp"

#include <asio.hpp>
#include <sstream>

using ::testing::_;
using ::testing::StrictMock;

class ServerConsoleTest : public ::testing::Test {
protected:
    asio::io_context io;
    StrictMock<ServerMock> server;
    ServerConsole console{server, io};

    std::string runConsole(const std::string& input)
    {
        std::istringstream in(input);
        std::ostringstream out;

        auto* oldCin = std::cin.rdbuf(in.rdbuf());
        auto* oldCout = std::cout.rdbuf(out.rdbuf());

        console.run();

        std::cin.rdbuf(oldCin);
        std::cout.rdbuf(oldCout);

        return out.str();
    }
};

TEST_F(ServerConsoleTest, ListCallsListClients) {
    EXPECT_CALL(server, listClients()).Times(1);
    runConsole("/list\n/quit\n");
}

TEST_F(ServerConsoleTest, KickCallsKickClient) {
    EXPECT_CALL(server, kickClient("Alice")).Times(1);
    runConsole("/kick Alice\n/quit\n");
}

TEST_F(ServerConsoleTest, QuitStopsIoContext) {
    runConsole("/quit\n");
    EXPECT_TRUE(io.stopped());
}

TEST_F(ServerConsoleTest, UnknownCommandPrintsMessage) {
    std::string output = runConsole("/hello\n/quit\n");
    EXPECT_NE(output.find("Unknown command"), std::string::npos);
}

TEST_F(ServerConsoleTest, PrintsAvailableCommands) {
    std::string output = runConsole("/quit\n");
    EXPECT_NE(output.find("Commands: /list"), std::string::npos);
}

TEST_F(ServerConsoleTest, ListDoesNotKickAnyone) {
    EXPECT_CALL(server, listClients()).Times(1);
    EXPECT_CALL(server, kickClient(_)).Times(0);
    runConsole("/list\n/quit\n");
}

TEST_F(ServerConsoleTest, MultipleCommands) {
    EXPECT_CALL(server, listClients()).Times(2);
    EXPECT_CALL(server, kickClient("Bob")).Times(1);
    runConsole("/list\n/kick Bob\n/list\n/quit\n");
}