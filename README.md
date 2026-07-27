# ChatSystem

A multi-client TCP chat application written in C++17 using Asio (standalone) for asynchronous networking and spdlog for server-side logging.

---

## Features

- Multiple simultaneous clients over TCP
- Asynchronous I/O on the server (single-threaded event loop, no thread-per-client)
- Username validation (uniqueness, non-empty)
- Server-side inactivity timeout (10 minutes)
- Admin console: list clients, kick users, shut down
- Hourly-rotating log files (`logs/chat_YYYY-MM-DD_HH.log`)
- Timestamped messages on the client

---

## Project Structure

```
ChatSystem/
├── CMakeLists.txt
├── Common/
│   └── include/
│       ├── Protocol.hpp      # Message builders and parsers (shared)
│       └── SocketUtils.hpp   # Thin wrappers around Asio read/write
├── Server/
│   ├── main.cpp
│   ├── include/
│   │   ├── Server.hpp
│   │   ├── ServerInterface.hpp
│   │   ├── Session.hpp
│   │   ├── SessionInterface.hpp
│   │   ├── ClientRegistry.hpp
│   │   ├── ClientRegistryInterface.hpp
│   │   ├── Logger.hpp
│   │   ├── LoggerInterface.hpp
│   │   ├── ServerConsole.hpp
│   │   └── ServerConsoleInterface.hpp
│   └── source/
│    │  ├── Server.cpp
│    │  ├── Session.cpp
│    │  ├── ClientRegistry.cpp
│    │  ├── Logger.cpp
│    │  └── ServerConsole.cpp
│   └── mock/
│    │  ├── ServerMock.cpp
│    │  ├── SessionMock.cpp
│    │  ├── ClientRegistryMock.cpp
│    │  ├── LoggerMock.cpp
│    │  └── ServerConsoleMock.cpp
│   └── test/
│       ├── ServerTest.cpp
│       ├── SessionTest.cpp
│       ├── ClientRegistryTest.cpp
│       ├── LoggerTest.cpp
│       └── ServerConsoleTest.cpp
└── Client/
    ├── main.cpp
    ├── include/
    │   └── ChatClient.hpp
    └── source/
    │   └── ChatClient.cpp
    └── mock/
    │   └── ChatClientMock.cpp
    └── test/
        └── ChatClientTest.cpp
```

---

## Prerequisites

| Dependency | Version | How to install (vcpkg) |
|---|---|---|
| [Asio](https://think-async.com/Asio/) (standalone) | ≥ 1.28 | `vcpkg install asio` |
| [spdlog](https://github.com/gabime/spdlog) | ≥ 1.12 | `vcpkg install spdlog` |
| [gtest]() | ≥  | `vcpkg install gtest` |
| CMake | ≥ 3.20 | — |
| C++17 compiler | — | MSVC 2019+, GCC 10+, Clang 11+ |

---

## Build

- Calling vckpg install, should be able to install all dependencies
- All listed in the vckpg.json

Produces two executables:
- `build/Release/ServerModule.exe`
- `build/Release/ClientModule.exe`

---

## Running

### Server

```
ServerModule.exe
```

Listens on port **54321** by default. Logs are written to `logs/` in the working directory.

**Admin commands** (typed in the server terminal):

| Command | Description |
|---|---|
| `/list` | Print all connected clients with IP and uptime |
| `/kick <username>` | Forcibly disconnect a user |
| `/quit` | Shut the server down gracefully |

### Client

```
ClientModule.exe
```

Prompts for server address (default `127.0.0.1`), port (default `54321`), and username.

**Client commands** (typed during the chat session):

| Command | Description |
|---|---|
| `/quit` | Disconnect from the server |
| *(any other text)* | Send as a chat message |

---

## Further Reading

| Document | Contents |
|---|---|
| [docs/architecture.md](docs/architecture.md) | Component diagram, threading model, data flow |
| [docs/protocol.md](docs/protocol.md) | Wire protocol, message formats, sequence diagrams |
