#include <ClientRegistry.hpp>
#include <Session.hpp>

bool ClientRegistry::add(const std::string& username, const std::string& ipAddress, std::shared_ptr<Session> session) {
    std::unique_lock<std::shared_mutex> lock(_mutex);   // automatically released when we go out of scope
    if (_clients.count(username)) return false;

    _clients[username] = ClientInfo { username,
                                      ipAddress,
                                      std::chrono::steady_clock::now(),
                                      std::move(session) };
    return true;
}
    
void ClientRegistry::remove(const std::string& username) {
    std::unique_lock lock(_mutex);
    _clients.erase(username);
}
    
bool ClientRegistry::exists(const std::string& username) const {
    std::shared_lock lock(_mutex);
    return (_clients.count(username) > 0);
}
    
void ClientRegistry::broadcast(const std::string& msg, const std::string& excludeUser) {
    // Collect shared_ptrs under the lock, then send outside to avoid
    // holding the lock while calling into Session
    // This prevents deadlocks
    std::vector<std::shared_ptr<Session>> targets;
    {
        std::shared_lock lock(_mutex);
        targets.reserve(_clients.size());
        for (const auto& [name, info] : _clients) {
            if (name != excludeUser) {
                targets.push_back(info.session);
            }
        }
    }

    for (const auto& s : targets) {
        s->send(msg);
    }
}
    
std::vector<ClientInfo> ClientRegistry::list() const {
    std::shared_lock lock(_mutex);
    std::vector<ClientInfo> result;
    result.reserve(_clients.size());
    for (auto& [name, info] : _clients) {
        result.push_back(info);
    }
    return result;
}
    
std::shared_ptr<Session> ClientRegistry::find(const std::string& username) const {
    std::shared_lock lock(_mutex);
    auto it = _clients.find(username);
    return (it != _clients.end() ? it->second.session : nullptr);
}
    
std::size_t ClientRegistry::count() const {
    std::shared_lock lock(_mutex);
    return _clients.size();
}