# DualSync-IPC

> A C++ operating systems project exploring networked and local chat.

[Course brief (PDF)](docs/Operating%20Systems_Project_Fall%202026-2027.pdf) · [مراجعة المتطلبات بالعربي](docs/requirements-review.ar.md) · [فهرس الإنجاز](docs/requirements-review.ar.md#checklist)

---

## 📌 Project Overview

1. **System A (TCP sockets and multithreading)**
   * The Linux server accepts multiple clients (`INADDR_ANY:8080`) and starts one worker thread per connection. Each received message is broadcast to all other connected clients under `std::mutex`.
   * Clients support a configurable Server IP (default `127.0.0.1`) and run a background receive thread so users can send messages to each other concurrently.
   * Tested locally via CLI and Qt GUI; cross-machine LAN test pending.

2. **System B (shared memory and synchronization)**
   * Implemented in `system-b-shm/` (`shm_common.h`, `shm_chat.cpp`) using POSIX Shared Memory (`shm_open`, `ftruncate`, `mmap`) with a 64-slot ring buffer (`ChatMemory`) tagged by `sender_pid`.
   * Process synchronization via POSIX named Semaphore (`sem_open`, `sem_timedwait`, `sem_post`) protects the critical section across local processes, recovers a stale lock if the owner dies, and cleans up `/dev/shm` objects when the last user disconnects.

3. **Qt interface**
   * Built with Qt6 Widgets (`gui/OS_Chat_System`) supporting both **Socket** (with Server IP input) and **Shared Memory** modes, live background receiver threads bridged via `QMetaObject::invokeMethod(..., Qt::QueuedConnection)`, and clean disconnect handling.

---

## 🏗️ System Architecture & Workflow Diagram

The diagram shows how **System A** handles concurrent connections. In the current code, the client handles `exit` locally and the server detects the closed connection.
- **Client Processes:** Independent Unix processes connecting over loopback TCP (`127.0.0.1:8080`) or another reachable server address.
- **Master Listener Thread:** Main server loop listening on port `8080`, continuously accepting new connections and adding each client socket to a mutex-protected list.
- **Worker Thread per Client:** Each accepted connection is handled by its own detached `std::thread` that reads incoming data and broadcasts it to the other connected clients, while the main thread continues accepting new clients.

<p align="center">
  <img src="docs/diagrams/system_a_workflow.png" alt="DualSync System A Architecture and Workflow Diagram" width="100%" />
</p>

### TCP and UDP Socket Lifecycles

This reference diagram compares connection-oriented TCP streams with UDP datagrams. **System A uses the TCP path on the left**; UDP is included for comparison.

<p align="center">
  <img src="docs/diagrams/tcp-udp-socket-lifecycle.png" alt="TCP and UDP socket lifecycles showing server and client API calls" width="100%" />
</p>

In the current Linux implementation:

- **Server:** `socket` → `bind` → `listen` → `accept`; each accepted client gets a worker thread that reads data and broadcasts it to the other clients, then removes the socket and calls `close` when the client disconnects.
- **Client:** `socket` → `connect`; a receive thread reads incoming messages while the main thread sends input to the server.
- The TCP diagram uses `recv` for receiving; this implementation uses POSIX `read` on the connected socket. UDP is not implemented. Messages are newline-delimited so partial reads never split or merge messages; `SIGPIPE` is ignored and sends use `MSG_NOSIGNAL`, and the server sets `SO_REUSEADDR` for quick restarts.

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
├── system-a-sockets/       # Networked Chat Engine (TCP Sockets + std::thread)
├── system-b-shm/           # Local Chat Engine (POSIX Shared Memory + Semaphores)
├── gui/                    # Qt6 Widgets Graphical Interface (Socket & SHM modes)
└── docs/
    ├── Operating Systems_Project_Fall 2026-2027.pdf
    ├── REQUIREMENTS_AND_GAP_ANALYSIS.md  # English requirements audit and gap list
    ├── requirements-review.ar.md  # Arabic review and checklist
    ├── diagrams/                  # Architecture and socket lifecycles
    └── screenshots/               # Terminal demo and GUI test captures
```

---

## 🛠️ Build & Run (Ubuntu / WSL)

```bash
# 1) System A (Sockets + Multithreading)
g++ -std=c++17 -pthread system-a-sockets/server.cpp -o system-a-sockets/server.out
g++ -std=c++17 -pthread system-a-sockets/client.cpp -o system-a-sockets/client.out

# 2) System B (Shared Memory + Semaphores)
g++ -std=c++17 -pthread system-b-shm/shm_chat.cpp -o system-b-shm/shm_chat.out -lrt

# 3) Qt6 GUI (connects to both Socket and Shared Memory)
cmake -B gui/build -S gui
cmake --build gui/build -j
```

**Running:**
- **Socket mode (GUI or CLI):** Start `./system-a-sockets/server.out`, then launch `./gui/build/OS_Chat_System` (or `./system-a-sockets/client.out`) in two windows, select `Socket`, enter the Server IP (`127.0.0.1` locally or LAN IP across machines), and click **Connect**.
- **Shared Memory mode (GUI or CLI):** Launch two instances of `./gui/build/OS_Chat_System` (or `./system-b-shm/shm_chat.out`) on the same machine, select `Shared Memory`, and click **Connect**.

---

## 🎓 Academic Context
* **Institution:** Egyptian E-Learning University (EELU) - Faculty of Computers & IT
* **Course:** Operating Systems (Fall 2026–2027)
* **Supervised by:** Dr. Wafaa Samy & Eng. Dyaa Elden Yahya
* **Project Team & Contributions:**
  1. **Ahmed Harby Makawy** — *Team Leader - Core Architecture & System A (Sockets & Multithreading)*
  2. **Ahmed Ali Ahmed** — *System A (Sockets & Multithreading)*
  3. **Andro Emil Nasry** — *System B (Shared Memory & Semaphores)*
  4. **Ahmed Saber Ahmed** — *System B (Shared Memory & Semaphores)*
  5. **Fatma Ahmed Mohamed** — *Graphical User Interface (Qt6 GUI)*
