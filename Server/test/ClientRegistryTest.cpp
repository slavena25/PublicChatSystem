#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ClientRegistry.hpp>

class ClientRegistryTest : public ::testing::Test {
public:
    std::unique_ptr<ClientRegistry> clientRegistryPtr = nullptr;

protected:
  void SetUp() override {
    Test::SetUp();
    clientRegistryPtr = std::make_unique<ClientRegistry>();
  }

  void TearDown() override {
    clientRegistryPtr.reset();
    Test::TearDown();
  }

  bool addClient(const std::string& username, const std::string& ipAddress = "127.0.0.1") {
    return clientRegistryPtr->add(username, ipAddress, nullptr);
  }
};

// -----------------------------------------------------------------------
// add()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, AddNewClientReturnsTrue)
{
    EXPECT_TRUE(clientRegistryPtr->add("alice", "127.0.0.1", nullptr));
}

TEST_F(ClientRegistryTest, AddDuplicateUsernameReturnsFalse)
{
    clientRegistryPtr->add("alice", "127.0.0.1", nullptr);
    EXPECT_FALSE(clientRegistryPtr->add("alice", "127.0.0.1", nullptr));
}

TEST_F(ClientRegistryTest, AddDuplicateUsernameDoesNotOverwrite)
{
    clientRegistryPtr->add("alice", "1.1.1.1", nullptr);
    clientRegistryPtr->add("alice", "2.2.2.2", nullptr); // should be rejected

    auto list = clientRegistryPtr->list();
    ASSERT_EQ(list.size(), 1u);
    EXPECT_EQ(list[0].ipAddress, "1.1.1.1");
}

// -----------------------------------------------------------------------
// exists()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, ExistsReturnsTrueForAddedClient)
{
    clientRegistryPtr->add("alice", "127.0.0.1", nullptr);
    EXPECT_TRUE(clientRegistryPtr->exists("alice"));
}

TEST_F(ClientRegistryTest, ExistsReturnsFalseForUnknownClient)
{
    EXPECT_FALSE(clientRegistryPtr->exists("nobody"));
}

TEST_F(ClientRegistryTest, ExistsReturnsFalseAfterRemove)
{
    addClient("alice");
    clientRegistryPtr->remove("alice");
    EXPECT_FALSE(clientRegistryPtr->exists("alice"));
}

// -----------------------------------------------------------------------
// remove()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, RemoveKnownClientReducesCount)
{
    addClient("alice");
    clientRegistryPtr->remove("alice");
    EXPECT_EQ(clientRegistryPtr->count(), 0u);
}

TEST_F(ClientRegistryTest, RemoveNonExistentClientDoesNotThrow)
{
    EXPECT_NO_THROW(clientRegistryPtr->remove("nobody"));
}

TEST_F(ClientRegistryTest, RemoveOnlyTargetedClient)
{
    addClient("alice");
    addClient("bob");
    clientRegistryPtr->remove("alice");

    EXPECT_FALSE(clientRegistryPtr->exists("alice"));
    EXPECT_TRUE(clientRegistryPtr->exists("bob"));
}

// -----------------------------------------------------------------------
// count()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, CountStartsAtZero)
{
    EXPECT_EQ(clientRegistryPtr->count(), 0u);
}

TEST_F(ClientRegistryTest, CountIncrementsOnAdd)
{
    addClient("alice");
    EXPECT_EQ(clientRegistryPtr->count(), 1u);
    addClient("bob");
    EXPECT_EQ(clientRegistryPtr->count(), 2u);
}

TEST_F(ClientRegistryTest, CountDecrementsOnRemove)
{
    addClient("alice");
    addClient("bob");
    clientRegistryPtr->remove("alice");
    EXPECT_EQ(clientRegistryPtr->count(), 1u);
}

TEST_F(ClientRegistryTest, CountNotAffectedByDuplicateAdd)
{
    addClient("alice");
    addClient("alice"); // rejected
    EXPECT_EQ(clientRegistryPtr->count(), 1u);
}

// -----------------------------------------------------------------------
// list()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, ListEmptyWhenNoClients)
{
    EXPECT_TRUE(clientRegistryPtr->list().empty());
}

TEST_F(ClientRegistryTest, ListReturnsCorrectUsernameAndIp)
{
    clientRegistryPtr->add("alice", "10.0.0.1", nullptr);

    auto list = clientRegistryPtr->list();
    ASSERT_EQ(list.size(), 1u);
    EXPECT_EQ(list[0].username, "alice");
    EXPECT_EQ(list[0].ipAddress, "10.0.0.1");
}

TEST_F(ClientRegistryTest, ListReturnsAllClients)
{
    addClient("alice");
    addClient("bob");
    addClient("carol");

    EXPECT_EQ(clientRegistryPtr->list().size(), 3u);
}

TEST_F(ClientRegistryTest, ListUpdatesAfterRemove)
{
    addClient("alice");
    addClient("bob");
    clientRegistryPtr->remove("alice");

    auto list = clientRegistryPtr->list();
    ASSERT_EQ(list.size(), 1u);
    EXPECT_EQ(list[0].username, "bob");
}

// -----------------------------------------------------------------------
// find()
// -----------------------------------------------------------------------

TEST_F(ClientRegistryTest, FindReturnsNullptrForUnknownClient)
{
    EXPECT_EQ(clientRegistryPtr->find("nobody"), nullptr);
}

TEST_F(ClientRegistryTest, FindReturnsNullptrAfterRemove)
{
    addClient("alice");
    clientRegistryPtr->remove("alice");
    EXPECT_EQ(clientRegistryPtr->find("alice"), nullptr);
}

TEST_F(ClientRegistryTest, FindReturnsStoredSessionPtr)
{
    // Use a non-null sentinel to verify the exact pointer is returned.
    // Session cannot be constructed without a real socket, so we use a
    // reinterpret cast purely as a unique address token — never dereferenced.
    auto sentinel = std::shared_ptr<Session>(
        reinterpret_cast<Session*>(0xDEAD), [](Session*) { /* no-op deleter */ });

    clientRegistryPtr->add("alice", "127.0.0.1", sentinel);
    EXPECT_EQ(clientRegistryPtr->find("alice"), sentinel);
}
