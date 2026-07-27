#include <ClientRegistry.hpp>
#include <Logger.hpp>
#include <Server.hpp>
#include <ServerConsole.hpp>
#include <Session.hpp>

#include <iostream>
#include <thread>

int main() {
    
    std::string port;
    socketUtils::printConsoleMsg("Server port (default 54321): ");
    std::getline(std::cin, port);
    auto isPortValid = all_of(port.begin(), port.end(), ::isdigit);
    if (port.empty() || isPortValid == false) {
        socketUtils::printConsoleMsg("Switching to default port.\n");
        port = "54321";
    }

    asio::io_context io;
    ClientRegistry registry;
    Logger logger;
    
    Server server(registry, logger, io, static_cast<unsigned short>(std::stoul(port)));
    server.start();

    // Start a separate thread for the I/O context to handle asynchronous operations
    std::thread ioThread([&io]()
                         { io.run(); });

    ServerConsole console(server, io);
    console.run();

    // Join the I/O thread to ensure it completes before exiting the program
    ioThread.join();
    socketUtils::printConsoleMsg("[Server] Goodbye.\n");

    return 0;
}