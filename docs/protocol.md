# Protocol

All messages are plain UTF-8 text, newline-terminated (`\n`). There is no binary framing or length prefix. Both sides use `asio::read_until(..., '\n')` to delimit messages.

---

## Message Reference

### Client → Server

| Message | Format | When sent |
|---|---|---|
| Join request | `JOIN <username>\n` | Immediately after TCP connection |
| Chat message | `<text>\n` | Any time after login is accepted |

### Server → Client

| Message | Format | Trigger |
|---|---|---|
| Login accepted | `OK Welcome, <username>` | Username is valid and unique |
| Username empty | `ERROR username can't be empty` | Client sent `JOIN ` with no name |
| Username taken | `ERROR username already taken` | Another session holds that name |
| Identify first | `ERROR please identify first with: JOIN <username>` | Message received before JOIN |
| User joined | `SERVER: <username> has joined` | Broadcast to all clients on login |
| User left | `SERVER: <username> has left` | Broadcast to all clients on disconnect |
| Chat broadcast | `<username>: <text>\n` | Broadcast to all clients on message |
| Kicked | `KICKED: You have been removed by the server.\n` | Admin used `/kick` |
| Timeout | `TIMEOUT You were disconnected for inactivity.\n` | 10 minutes of no messages |

---

## Sequence Diagrams

### Successful Login

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server

    C->>S: TCP connect
    S-->>C: (connection accepted)

    C->>S: JOIN alice\n
    S-->>C: OK Welcome, alice
    S-->>S: broadcast: SERVER: alice has joined
    Note over C,S: Client is now in the chat
```

### Username Already Taken

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server

    C->>S: JOIN alice\n
    S-->>C: ERROR username taken\n

    C->>S: JOIN alice2\n
    S-->>C: Welcome, alice2\n
```

### Chat Message

```mermaid
sequenceDiagram
    participant A as Client A (alice)
    participant S as Server
    participant B as Client B (bob)

    A->>S: hello everyone\n
    S-->>A: alice: hello everyone\n
    S-->>B: alice: hello everyone\n
```

### Graceful Client Disconnect (/quit)

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    participant O as Other Clients

    C->>S: (socket closed)
    S-->>O: SERVER: alice has left
    Note over C: io_context stopped, process exits
```

### Server Kicks a Client

```mermaid
sequenceDiagram
    participant ADM as Server Admin
    participant S as Server
    participant C as Client (target)
    participant O as Other Clients

    ADM->>S: /kick alice
    S-->>C: KICKED: You have been removed by the server.\n
    S-->>O: SERVER: alicehas left\n
    Note over C: handleLine detects KICKED prefix,\ncloses socket, io.stop()
```

### Inactivity Timeout

```mermaid
sequenceDiagram
    participant S as Server
    participant C as Client

    Note over S: steady_timer fires after 10 min
    S-->>C: TIMEOUT You were disconnected for inactivity.\n
    Note over C: handleLine detects TIMEOUT prefix,\ncloses socket, io.stop()
```

### Server Shutdown (/quit)

```mermaid
sequenceDiagram
    participant ADM as Server Admin
    participant S as Server
    participant C1 as Client A
    participant C2 as Client B

    ADM->>S: /quit
    S->>S: io_context::stop()
    Note over S: All Session sockets closed by OS
    Note over C1,C2: onRead fires with error_code,\nhandleDisconnect() called,\nio.stop() → process exits
```

---

## Client-Side Login State Machine

```mermaid
flowchart TD
    A([TCP Connected]) --> B[Send JOIN username]
    B --> C{Read response}
    C -->|OK Welcome,...| D([Login accepted\nBegin async chat loop])
    C -->|ERROR...empty| E[Prompt new username]
    C -->|ERROR...taken| E
    C -->|SERVER:...| F[Ignore, re-read]
    E --> B
    F --> C
```

---

## Message Classification (client-side parser)

`Protocol.hpp` classifies incoming lines using prefix matching (`rfind(..., 0) == 0`):

| Prefix / substring | Classified as |
|---|---|
| `OK` (prefix) | `LoginResponse::Accepted` |
| contains `empty` | `LoginResponse::Empty` |
| contains `already taken` | `LoginResponse::Taken` |
| `SERVER:` (prefix) | `LoginResponse::Server` |
| `KICKED ` (prefix) | disconnect event |
| `TIMEOUT ` (prefix) | disconnect event |
