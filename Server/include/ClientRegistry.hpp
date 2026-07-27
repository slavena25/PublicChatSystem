#ifndef CLIENTREGISTRY_HPP
#define CLIENTREGISTRY_HPP

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <ClientRegistryInterface.hpp>

class ClientRegistry : public ClientRegistryInterface {
public:
    /// Constructor
    ClientRegistry() = default;
    
    /// Desctructor
    ~ClientRegistry() = default;

    /// @brief Add a new client to the session
    /// @param username username that the client chose
    /// @param ipAddress ip of the client
    /// @param session session that the client joined
    /// @return true if the client was added successfully, false otherwise
    bool add(const std::string& username, const std::string& ipAddress, std::shared_ptr<Session> session) override;

    /// @brief Remove a client from the registry
    /// @param username username of the client that will be removed
    void remove(const std::string& username) override;

    /// @brief Checks if a client already exists
    /// @param username name that has to be checked
    /// @return true if the client exists, false otherwise
    bool exists(const std::string& username) const override;

    /// @brief broadcasts a message
    /// @param msg message that will be broadcasted
    /// @param excludeUser check if the user is still valid
    void broadcast(const std::string& msg, const std::string& excludeUser = "") override;

    /// @brief List all of the clients
    /// @return a vector with all of the clients currently in the session
    std::vector<ClientInfo> list() const override;

    /// @brief Find whether a client is currently in the session
    /// @param username name of the client
    /// @return return a ptr to the session of the client
    std::shared_ptr<Session> find(const std::string& username) const override;

    /// @brief Count the clients
    /// @return return the number of clients
    std::size_t count() const override;

private:
    mutable std::shared_mutex _mutex;                       ///< mutex to protect shared resources
    std::unordered_map<std::string, ClientInfo> _clients;   ///< map with all of the clients for easy access

};
#endif // CLIENTREGISTRY_HPP