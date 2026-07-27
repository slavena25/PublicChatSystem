# Architecture

## High-Level Overview

The system is split into three layers:

- **Common** – shared header-only protocol and socket utilities, compiled into both binaries.
- **Server** – single process, single I/O thread, handles any number of clients asynchronously.
- **Client** – one process per user, two threads (I/O + stdin).

---

## Component Diagram

```mermaid
graph TD
    subgraph Common["Common (header-only)"]
        P[Protocol.hpp]
        SU[SocketUtils.hpp]
    end

    subgraph Server Process
        SM[main.cpp]
        SRV[Server]
        SC[ServerConsole]
        REG[ClientRegistry]
        LOG[Logger]
        S1[Session A]
        S2[Session B]
        SN[Session N...]
    end

    subgraph Client Process
        CM[main.cpp]
        CC[ChatClient]
    end

    SM --> SRV
    SM --> SC
    SRV --> REG
    SRV --> LOG
    SRV --> S1
    SRV --> S2
    SRV --> SN
    REG --> S1
    REG --> S2
    REG --> SN

    SRV -.uses.-> P
    SRV -.uses.-> SU
    CC -.uses.-> P
    CC -.uses.-> SU

    CM --> CC
```

---

## Component Responsibilities

| Component | Responsibility |
|---|---|
| `Server` | Owns the TCP acceptor; creates a `Session` for every new connection; routes join/message/leave events |
| `Session` | Owns one TCP socket; manages async read/write queues, inactivity timer, and login handshake |
| `ClientRegistry` | Thread-safe map of username → `ClientInfo`; handles broadcast with deadlock-safe locking |
| `Logger` | Wraps spdlog; writes to hourly-rotating log files in `logs/` |
| `ServerConsole` | Reads stdin on the main thread; dispatches `/list`, `/kick`, `/quit` to `Server` |
| `ChatClient` | Manages the client-side socket, async read loop, and synchronous login handshake |
| `Protocol.hpp` | Stateless free functions that build and parse all wire messages |
| `SocketUtils.hpp` | Thin wrappers: `read`, `write`, `extractLine`, `closeSocket`, `printConsoleMsg` |

---

## Threading Model

### Server

```
┌─────────────────────────────────────┐
│           Server Process            │
│                                     │
│  Main Thread                        │
│  └─ ServerConsole::run()            │
│     (blocking stdin read loop)      │
│                                     │
│  I/O Thread                         │
│  └─ io_context::run()               │
│     ├─ async_accept callbacks        │
│     ├─ Session::onRead callbacks    │
│     ├─ Session::onWrite callbacks   │
│     └─ steady_timer callbacks       │
└─────────────────────────────────────┘
```

All Asio callbacks execute on the I/O thread. `ClientRegistry` uses a `shared_mutex` to protect concurrent access from the main thread (`/list`, `/kick` commands) and the I/O thread (join/leave/broadcast events).

### Client

```
┌─────────────────────────────────────┐
│           Client Process            │
│                                     │
│  Main Thread                        │
│  └─ io_context::run()               │
│     ├─ ChatClient::onRead           │
│     └─ ChatClient::onWrite          │
│                                     │
│  SendLoop Thread (detached)         │
│  └─ ChatClient::sendLoop()          │
│     (blocking stdin read loop)      │
└─────────────────────────────────────┘
```

`sendLoop` posts writes via `asio::post` into the I/O thread's executor, making the write queue access single-threaded and lock-free. When the server disconnects or the user types `/quit`, `io_context::stop()` is called, which unblocks `io.run()` in the main thread and allows it to exit cleanly.

---

## Data Flow — Sending a Chat Message

```
sendLoop thread          Main thread (io_context)          Server
     │                           │                            │
     │── std::getline ──────────►│                            │
     │                           │                            │
     │── asio::post ────────────►│                            │
     │                 onPostWrite()                          │
     │                 _writeQueue.push_back()                │
     │                 doWrite()                              │
     │                 async_write ───────────────────────────►│
     │                           │                onRead()    │
     │                           │         handleLine()       │
     │                           │         broadcast()        │
     │◄──────────────────────────────────── async_write ──────│
     │                 onRead()  │                            │
     │              handleLine() │                            │
     │          printWithTimestamp()                          │
```

---

## Client Module

### Startup
`main.cpp` prompts the user for:
- **Server address** (default: `127.0.0.1`)
- **Server port** (default: `54321`)
- **Username**

`ChatClient` is then constructed, which immediately calls `connectToServer()` — a synchronous call that resolves the host and establishes the TCP connection. If the connection fails, `serverConnectionSuccess()` returns `false` and the process exits.

### Login Phase (Synchronous)
`start()` enters a blocking loop calling `validateUsername()` until login is accepted:

1. Sends `JOIN <username>\n` synchronously via `socketUtils::write`.
2. Reads the server response synchronously via `socketUtils::read`.
3. Parses the response with `protocol::parseLoginResponse`:
   - **Accepted** (`OK` prefix) — exits the loop and begins the async chat phase.
   - **Empty** (`empty` substring) — prints an error and prompts for a new username.
   - **Taken** (`already taken` substring) — prompts for a different username.
   - **Server** (`SERVER:` prefix) — another client joined concurrently; reads one more response and re-evaluates.

### Async Chat Phase
After successful login:
- `doRead()` starts an `async_read_until` loop on the I/O thread.
- A detached `sendThread` runs `sendLoop()`, which reads stdin line-by-line.
- Messages are dispatched via `postWrite()` → `asio::post` → `onPostWrite()` → `_writeQueue` → `doWrite()`.

### Shutdown
| Trigger | Mechanism |
|---|---|
| User types `/quit` | `sendLoop` sets `_running = false`, closes socket, calls `io.stop()` |
| Server sends TIMEOUT | `handleLine` detects `TIMEOUT ` prefix, sets `_running = false`, closes socket; no pending I/O → `io.run()` returns |
| Socket error on read/write | `handleDisconnect()` called; sets `_running = false`, calls `io.stop()` |

---

## Server Module

### Startup
`main.cpp` constructs `Server` bound to port `54321` (compile-time constant). `server.start()` arms the first `async_accept`. A dedicated `ioThread` then calls `io.run()`. The main thread blocks in `ServerConsole::run()`.

### Session Lifecycle
```
doAccept()
  └─ async_accept fires → onAccept()
       └─ createSession() — binds handleJoin / handleMessage / handleLeave callbacks
            └─ session->start()
                 ├─ resetTimer()     (10-minute inactivity timer)
                 └─ doRead()         (async read loop begins)
```

On every received line:
- **Before login** (`_isIdentified == false`): `parseJoinRequest()` validates the username and fires the `JoinHandler` callback, which registers the client in `ClientRegistry` and sends a broadcast.
- **After login**: `resetTimer()` resets the inactivity timer; `MessageHandler` callback broadcasts the message to all other sessions.

On disconnect (socket error, kick, or timeout), `beginDisconnect()`:
1. Cancels the inactivity timer.
2. Fires `LeaveHandler` (removes client from `ClientRegistry`, broadcasts leave message).
3. Guards against double-disconnect with the `_disconnecting` flag.

### Admin Commands
`ServerConsole` parses input on the main thread and dispatches to `Server`:

| Command | Action |
|---|---|
| `/list` | Calls `ClientRegistry::list()` and prints connected usernames, IPs, and connect times |
| `/kick <username>` | Calls `ClientRegistry::find()` then `session->kick()`, which posts `onKick()` onto the I/O thread |
| `/quit` | Calls `io.stop()`; `ioThread` unblocks; `ServerConsole::run()` returns; process exits |
