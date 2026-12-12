# DualSync-IPC

> A low-level dual-engine messaging suite in C++ exploring **TCP/IP Sockets with Multithreading** and **Windows Shared Memory with Semaphore Synchronization**.

---

## 📌 Project Overview
The project requirements call for two Inter-Process Communication (IPC) paradigms and a GUI. The current repository contains the source for System A; the System B and GUI source files are not included yet.

1. **System A (Networked - Multi-threaded Sockets):** 
   * Client-Server architecture over TCP/IP (`socket`, `bind`, `listen`, `accept`, `connect`).
   * Concurrent multi-client communication using C++ Threads (`std::thread`).
   * Uses the Windows Winsock API for TCP communication.
   * Supports communication across different machines over the network.

2. **System B (Local - Synchronized Shared Memory, required; source not included yet):**
   * Local messaging using Windows shared memory (`CreateFileMapping` / `MapViewOfFile`).
   * Process synchronization using Windows semaphores (`CreateSemaphore` / `WaitForSingleObject` / `ReleaseSemaphore`).
   * Operates between independent processes on the same machine.

3. **User Interface (Simple GUI, required; source not included yet):**
   * A graphical interface connecting to both messaging engines.

---

## 🏗️ System Architecture & Workflow Diagram

The diagram below illustrates the end-to-end dataflow and concurrency model of **System A**:
- **Client Processes:** Independent Windows processes connecting over loopback TCP (`127.0.0.1:8080`).
- **Master Listener Thread:** Main server loop listening on port `8080`, continuously accepting new connections and assigning incremental client IDs.
- **Worker Thread:** Each connected client is immediately offloaded to a detached background worker thread (`std::thread::detach`), ensuring non-blocking concurrent communication.

<p align="center">
  <img src="docs/diagrams/system_a_workflow.png" alt="DualSync System A Architecture and Workflow Diagram" width="100%" />
</p>

---

## 📸 Live Demonstrations

### Earlier System A Demo (Linux/WSL)
This screenshot records the earlier multi-client TCP demo. It predates the Windows conversion and is retained as historical evidence:

<p align="center">
  <img src="docs/screenshots/socket_chat_demo.jpg" alt="DualSync System A Terminal Sockets Demo" width="95%" />
</p>

---

## 📂 Project Architecture
```text
DualSync-IPC/
├── system-a-sockets/       # Networked Chat Engine (Sockets + Threads)
└── docs/                   # Documentation, Diagrams, and Screenshots
    ├── diagrams/           # System Workflow & Architecture Diagrams
    └── screenshots/        # Workflow diagram and earlier socket demo
```

No project files or folders were added. `client.cpp` and `server.cpp` now use Windows Winsock; `common.h` contains only shared constants and needs no OS-specific changes. System B and the GUI are still required project work, but their source is not present in this repository.

### Windows Build and Run

Use a C++ compiler on Windows, such as Visual Studio or MinGW-w64. The Winsock library must be linked when building the programs.

With Visual Studio Developer Command Prompt:

```bat
cl /EHsc system-a-sockets\client.cpp /Fe:client.exe /link Ws2_32.lib
cl /EHsc system-a-sockets\server.cpp /Fe:server.exe /link Ws2_32.lib
```

With MinGW-w64:

```powershell
g++ system-a-sockets\client.cpp -o client.exe -lws2_32
g++ system-a-sockets\server.cpp -o server.exe -lws2_32
```

Run `server.exe` first, then run one or more copies of `client.exe` in separate terminals. The client connects to `127.0.0.1:8080`. Type a message and press Enter; type `exit` to close the client. The server prints messages received from each client; messages are not relayed to the other clients yet. For communication between different computers, replace `127.0.0.1` in `client.cpp` with the server computer's IPv4 address and allow TCP port `8080` in Windows Firewall.

The source workflow remains:

```text
Client: WSAStartup → socket → connect → send → closesocket → WSACleanup
Server: WSAStartup → socket → bind → listen → accept → recv (repeat for each client)
```

The documentation images were created before the Windows conversion. They are not source files and were not changed; capture new screenshots on Windows when documenting the converted implementation.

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
