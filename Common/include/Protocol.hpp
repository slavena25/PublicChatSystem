#ifndef PROTOCOL_HPP
#define PROTOCOL_HPP

#include <string>

namespace protocol {

enum class LoginResponse {  // Response after login attempt
    Accepted,
    Empty,
    Taken,
    Server,
    Unknown
};

enum class UserCommand {    // User command request
    Quit,
    Message, 
    Empty,
    Unknown
};

enum class ServerCommand {  // Server command
    List,
    Kick,
    Quit,
    Unknown
};

// ------------- Message builders -------------

// ------------- Requests from Client to Server -------------
inline std::string joinRequest(const std::string& username) {
    return "JOIN " + username + "\n";
}

// ------------- Response from Server to Client -------------
inline std::string joinAccepted(const std::string& username) {  // Username accepted
    return "OK Welcome, " + username;
}

inline std::string usernameTaken() {    // Request denied, because username taken
    return "ERROR username already taken";
}

inline std::string usernameEmpty() {    // Request denied, because username empty
    return "ERROR username can't be empty";
}


inline std::string identifyFirst() {    // Request denied, trouble identifying
    return "ERROR please identify first with: JOIN <username>";
}

// ------------- Events from Server to Client -------------
inline std::string joinServer(const std::string& username) {    // On joining the server
    return "SERVER: " + username + " has joined";
}

inline std::string leaveServer(const std::string& username) {   // On leaving the server 
    return "SERVER: " + username + " has left";
}

inline std::string broadcastMessage(const std::string& username, const std::string& text) { // Broadcast message from a user
    return username + ": " + text;
}

// ------------- Server kicking out Client -------------
inline std::string kicked(const std::string& username) {    // On kicking a user from the server
    return "KICKED You have been removed by the server";
}

inline std::string timeout(const std::string& username, const std::string& text) { // On timeout of a user from the server
    return "TIMEOUT You were disconnected for inactivity";
}

// ------------- Message Classifiers -------------
inline bool isJoinRequested(const std::string& line) {  // Check if the user is trying to join the server
    return line.rfind("JOIN ", 0) == 0;
}

inline bool isServerMessage(const std::string& line) {  // Check if the message is from the server
    return line.rfind("SERVER:", 0) == 0;
}

inline bool isTimeout(const std::string& line) {        // Check if the user was disconnected for inactivity
    return line.rfind("TIMEOUT ", 0) == 0;
}

inline bool isKick(const std::string& line) {           // Check if the user was kicked from the server
    return line.rfind("KICKED ", 0) == 0;
}

// ------------- Username check response -------------
inline bool usernameAccepted(const std::string& line) { // Check if the username was accepted
    return line.rfind("OK", 0) == 0;
}

inline bool usernameEmpty(const std::string& line) {    // Check if the username was empty
    return line.rfind("empty") != std::string::npos;
}

inline bool usernameTaken(const std::string& line) {    // Check if the username was already taken
    return line.find("already taken") != std::string::npos;
}

inline LoginResponse parseLoginResponse(const std::string& line) {  // Parse the response from the server after a login attempt
    auto response = LoginResponse::Unknown;
    if (usernameEmpty(line)) {
        response = LoginResponse::Empty;
    } else if (usernameAccepted(line)) {
        response = LoginResponse::Accepted;
    } else if (usernameTaken(line)) {
        response = LoginResponse::Taken;
    } else if (isServerMessage(line)) {
        response = LoginResponse::Server;
    }

    return response;
}

// ------------- User command parser -------------
inline UserCommand parseUserCommand(const std::string& line) {      // Parse the command from the user
    auto command = UserCommand::Unknown;
    if (line == "/quit") {
        command = UserCommand::Quit;
    } else if (line.empty()) {
        command = UserCommand::Empty;
    } else if (line.empty() == false) {
        command = UserCommand::Message;
    }
    return command;
}

// ------------- Server command parser -------------
inline ServerCommand parseServerCommand(const std::string& line) {  // Parse the command from the server
    auto command = ServerCommand::Unknown;
    if (line == "/list") {
        command = ServerCommand::List;
    } else if (line.size() > 6 && line.substr(0, 6) == "/kick ") {
        command = ServerCommand::Kick;
    } else if (line == "/quit") {
        command = ServerCommand::Quit;
    }
    return command;
}

} // namespace protocol

#endif // PROTOCOL_HPP