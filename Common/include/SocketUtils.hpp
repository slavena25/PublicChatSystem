#ifndef SOCKETUTILS_HPP
#define SOCKETUTILS_HPP

#include <asio.hpp>
#include <string>
#include <iostream>

namespace socketUtils {
    
inline std::string extractLine(asio::streambuf& buf) {    // Extract a line from the stream buffer
    std::istream is(&buf);
    std::string line;
    std::getline(is, line);

    if (line.empty() == false && line.back() == '\r') {
        line.pop_back();
    }
    return line;
}

inline void closeSocket(asio::ip::tcp::socket& socket) {    // Close the socket connection
    asio::error_code ec;
    socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
    socket.close(ec);
}

inline void write(asio::ip::tcp::socket& socket, 
    std::string_view msg, asio::error_code& ec) {
        asio::write(socket, asio::buffer(msg), ec);
}

inline asio::error_code read(asio::ip::tcp::socket& socket, // Read data from the socket until a newline character is encountered
    asio::streambuf& buffer, asio::error_code& ec)
{
    asio::read_until(socket, buffer, '\n', ec);
    return ec;
}

inline void printConsoleMsg(const std::string& msg) {       // Print a message to the console
    std::cout << msg;
}


} // namespace socketUtils

#endif // SOCKETUTILS_HPP