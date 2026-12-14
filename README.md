# DualSync-IPC

> A C++ operating systems project exploring networked and local chat.

[Course brief (PDF)](docs/Operating%20Systems_Project_Fall%202026-2027.pdf) · [مراجعة المتطلبات بالعربي](docs/requirements-review.ar.md) · [فهرس الإنجاز](docs/requirements-review.ar.md#checklist)

---

## 📌 Project Overview

1. **System A (TCP sockets and multithreading)**
   * The Linux server accepts multiple clients and starts one worker thread per connection.
   * Clients send messages to the server, which prints them. Message forwarding and client-side receiving are pending.
   * The client currently connects to `127.0.0.1:8080`. Chat across machines still needs a reachable server address and a two-machine test.

2. **System B (shared memory and synchronization)**
   * The planned local chat will use shared memory and synchronization between processes. This system is still pending.

3. **Qt interface**
   * The window supports a username, mode selection and a local message history. Neither mode is connected to a messaging engine yet.

---

## 🏗️ System Architecture & Workflow Diagram

The diagram shows how **System A** handles concurrent connections. In the current code, the client handles `exit` locally and the server detects the closed connection.
- **Client Processes:** Independent Unix processes connecting over loopback TCP (`127.0.0.1:8080`).
- **Master Listener Thread:** Main server loop listening on port `8080`, continuously accepting new connections and assigning incremental client IDs.
- **Worker Thread per Client:** Each accepted connection is handled by its own detached `std::thread`. Socket reads are blocking within that worker, while the main thread continues accepting other clients.

<p align="center">
  <img src="docs/diagrams/system_a_workflow.png" alt="DualSync System A Architecture and Workflow Diagram" width="100%" />
</p>

### TCP and UDP Socket Lifecycles

This reference diagram compares connection-oriented TCP streams with UDP datagrams. **System A uses the TCP path on the left**; UDP is included for comparison.

<p align="center">
  <img src="docs/diagrams/tcp-udp-socket-lifecycle.png" alt="TCP and UDP socket lifecycles showing server and client API calls" width="100%" />
</p>

In the current Linux implementation:

- **Server:** `socket` → `bind` → `listen` → `accept`; each accepted client gets a worker thread that receives and prints data using `read`, then calls `close` when the client disconnects.
- **Client:** `socket` → `connect` → `send` → `close`.
- The TCP diagram uses `recv` for receiving; this implementation uses POSIX `read` on the connected socket. The diagram illustrates two-way communication, while the current code sends messages from clients to the server only. Relaying messages between clients is still required for a full chat. UDP is not implemented.

---

## 📸 Live Demonstrations

### System A terminal demo
Multiple TCP clients (`Client 1`, `Client 2`) concurrently send messages to the multi-threaded server running on `127.0.0.1:8080`:

<p align="center">
  <img src="docs/screenshots/socket_chat_demo.jpg" alt="DualSync System A Terminal Sockets Demo" width="95%" />
</p>

---

## 📂 Project Architecture
```text
DualSync-IPC/
├── system-a-sockets/       # Linux TCP server and client
├── gui/                    # Qt Widgets interface
└── docs/
    ├── Operating Systems_Project_Fall 2026-2027.pdf
    ├── requirements-review.ar.md  # Arabic review and checklist
    ├── diagrams/                  # Architecture and socket lifecycles
    └── screenshots/               # Terminal demo and GUI test captures
```

---

## 🎓 Academic Context
* **Institution:** Egyptian E-Learning University (EELU) - Faculty of Computers & IT
* **Course:** Operating Systems (Fall 2026–2027)
* **Supervised by:** Dr. Wafaa Samy & Eng. Dyaa Elden Yahya
* **Project Team:**
  1. Ahmed Harby Makawy (Team Leader - Core Architecture)
  2. Andro Emil Nasry
  3. Ahmed Ali Ahmed
  4. Ahmed Saber Ahmed
  5. Fatma Ahmed Mohamed
