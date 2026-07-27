#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <Server.hpp>
#include <ClientRegistryMock.hpp>
#include <LoggerMock.hpp>
#include <SessionMock.hpp>

using namespace testing;

class ServerTest : public Test {
protected:
    asio::io_context io;
    StrictMock<ClientRegistryMock> registry;
    StrictMock<LoggerMock> logger;

    Server server{registry, logger, io, 5555};

    std::string captureOutput(std::function<void()> fn)
    {
        std::ostringstream out;
        auto* old = std::cout.rdbuf(out.rdbuf());

        fn();

        std::cout.rdbuf(old);
        return out.str();
    }
};

TEST_F(ServerTest, ListClientsWhenEmpty) {
    EXPECT_CALL(registry, list()).WillOnce(Return(std::vector<ClientInfo>{}));
    auto output = captureOutput([&] {
        server.listClients();
    });

    EXPECT_NE(output.find("No clients connected."), std::string::npos);
}

TEST_F(ServerTest, ListClientsPrintsConnectedClients) {
    ClientInfo client;
    client.username = "Alice";
    client.ipAddress = "127.0.0.1";
    client.connectTime = std::chrono::steady_clock::now();

    EXPECT_CALL(registry, list()).WillOnce(Return(std::vector<ClientInfo>{client}));

    auto output = captureOutput([&] {
        server.listClients();
    });

    EXPECT_NE(output.find("Alice"), std::string::npos);
    EXPECT_NE(output.find("127.0.0.1"), std::string::npos);
}

TEST_F(ServerTest, KickUnknownClient) {
    EXPECT_CALL(registry, find("Alice")).WillOnce(Return(nullptr));

    auto output = captureOutput([&] {
        server.kickClient("Alice");
    });

    EXPECT_NE(output.find("User Alice is not connected"), std::string::npos);
}