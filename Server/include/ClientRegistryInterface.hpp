#ifndef CLIENTREGISTRYINTERFACE_HPP
#define CLIENTREGISTRYINTERFACE_HPP

#include <chrono>
#include <memory>
#include <string>
#include <vector>

// Session class is used as a shared_ptr in ClientInfo, so we don't need the full definition here.
class Session;

/// @brief Struct that holds information about a client
struct ClientInfo {
    std::string username;
    std::string ipAddress;
    std::chrono::steady_clock::time_point connectTime;
    std::shared_ptr<Session> session;
};

class ClientRegistryInterface {
public:
    /// @brief Constructor
    ClientRegistryInterface() = default;

    /// @brief Destructor
    virtual ~ClientRegistryInterface() = default;

    /// @brief Add a new client to the session
    /// @param username username that the client chose
    /// @param ipAddress ip of the client
    /// @param session session that the client joined
    /// @return true if the client was added successfully, false otherwise
    virtual bool add(const std::string& username, const std::string& ipAddress, std::shared_ptr<Session> session) = 0;

    /// @brief Remove a client from the registry
    /// @param username username of the client that will be removed
    virtual void remove(const std::string& username) = 0;

    /// @brief Checks if a client already exists
    /// @param username name that has to be checked
    /// @return true if the client exists, false otherwise
    virtual bool exists(const std::string& username) const = 0;

    /// @brief broadcasts a message
    /// @param msg message that will be broadcasted
    /// @param excludeUser check if the user is still valid
    virtual void broadcast(const std::string& msg, const std::string& excludeUser = "") = 0;

    /// @brief List all of the clients
    /// @return a vector with all of the clients currently in the session
    virtual std::vector<ClientInfo> list() const = 0;

    /// @brief Find whether a client is currently in the session
    /// @param username name of the client
    /// @return return a ptr to the session of the client
    virtual std::shared_ptr<Session> find(const std::string& username) const = 0;

    /// @brief Count the clients
    /// @return return the number of clients
    virtual std::size_t count() const = 0;
};

#endif // CLIENTREGISTRYINTERFACE_HPP