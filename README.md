# DualSync-IPC

> A C++ operating systems project exploring networked and local chat.

[Course brief (PDF)](docs/Operating%20Systems_Project_Fall%202026-2027.pdf) · [Demo video (3:46)](docs/video/DualSync-IPC_Demo.mp4) · [مراجعة المتطلبات بالعربي](docs/requirements-review.ar.md) · [فهرس الإنجاز](docs/requirements-review.ar.md#checklist)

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

### 🎬 Demo video

[![Play the DualSync-IPC demo](docs/video/thumbnail.png)](docs/video/DualSync-IPC_Demo.mp4)

**3:46 · 1920×1080 · 30 fps · English narration · 51 caption cues**

The video walks through both engines in 11 scenes: title and roadmap, animated architecture diagrams, real captured CLI and Qt6 GUI two-way sessions for **System A** and **System B**, engineering hardening, and run instructions. The chat demos use the team's first names with casual American English chat slang (`hru`, `wbu?`, `ngl`, `fr`, `cya`); the voiceover and [SRT](docs/video/DualSync-IPC_Demo.srt) use clear English. See the [production notes](docs/video/README.md) for what is real capture, what is explanatory animation, and the remaining LAN-test caveat.

[Watch / download MP4](docs/video/DualSync-IPC_Demo.mp4) · [Storyboard](docs/video/STORYBOARD.md) · [Narration script](docs/video/NARRATION.md) · [SRT subtitles](docs/video/DualSync-IPC_Demo.srt) · [Production notes](docs/video/README.md)

### 📷 Screenshot previews

The four preview slides below are composed from **real captured sessions** of the compiled binaries (GUI frames come from the actual Qt6 windows; the chat demos use the team members' first names as usernames). The static slides lay the captures out on one canvas for readability.

| System A — Sockets + Multithreading | System B — Shared Memory + Semaphores |
|---|---|
| <a href="docs/screenshots/socket_cli_demo.png"><img src="docs/screenshots/socket_cli_demo.png" alt="System A CLI socket chat: server with Harby and Ali connected" width="100%" /></a><br><sub><b>CLI:</b> server + two clients exchanging messages</sub> | <a href="docs/screenshots/shm_cli_demo.png"><img src="docs/screenshots/shm_cli_demo.png" alt="System B CLI shared-memory chat: Andro and Saber" width="100%" /></a><br><sub><b>CLI:</b> two processes, no server</sub> |
| <a href="docs/screenshots/socket_gui_two_way.png"><img src="docs/screenshots/socket_gui_two_way.png" alt="System A Qt6 GUI: Harby and Fatma in two-way Socket-mode chat" width="100%" /></a><br><sub><b>GUI:</b> two real Qt6 windows in Socket mode (Harby ↔ Fatma)</sub> | <a href="docs/screenshots/shm_gui_two_way.png"><img src="docs/screenshots/shm_gui_two_way.png" alt="System B Qt6 GUI: Andro and Fatma in two-way Shared Memory chat" width="100%" /></a><br><sub><b>GUI:</b> two real Qt6 windows in Shared Memory mode (Andro ↔ Fatma)</sub> |

Earlier captures (`review-socket.png`, `review-shared-memory.png`, `socket_chat_demo.jpg`) are kept under [`docs/screenshots/archive/`](docs/screenshots/archive/). Same-machine runs are verified; the two-machine LAN test is still pending.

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
    ├── requirements-review.ar.md         # Arabic review and checklist
    ├── diagrams/                  # Architecture and socket lifecycles
    ├── presentation/              # English presentation deck (PDF + slide PNGs)
    ├── screenshots/               # Live CLI + GUI preview slides (archive/ holds superseded captures)
    └── video/                     # 3:46 demo MP4 (English narration), SRT, storyboard, narration, thumbnail, notes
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
