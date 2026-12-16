# Operating Systems Project — Requirements Analysis & Gap Audit

> **Source Document:** [`docs/Operating Systems_Project_Fall 2026-2027.pdf`](./Operating%20Systems_Project_Fall%202026-2027.pdf)  
> **Project:** DualSync-IPC (`Operating Systems` — Fall 2026–2027)  
> **Audit Date:** 2026-12-16 (Submission Deadline: **Friday, 18/12/2026 at 11:59 PM**)

---

## 1. Official Requirements Transcription (From PDF)

- **Course Name:** Operating Systems
- **Semester:** Fall 2026–2027
- **Groups:** 5 students in each project team
- **Grading:** 6 marks
- **Project Title:** `(Multi-Threaded System) Project`
- **Programming Language:** `C/C++`
- **Core Requirements:**
  > Implement **two chat systems** (i.e. users can send messages to each other) with a **simple graphical user interface (GUI)** with **two different ways** as follows:
  > - **a. Using Sockets and Multithreading.**  
  >   *(hint: the users of this chat system can be on the same machine but we need them also on different machines and communicate through the network)*
  > - **b. Using Shared-Memory and Synchronization (e.g. Semaphores).**  
  >   *(hint: the users of this chat system can be on the same machine)*
- **Due Dates & Deliverables:**
  1. **Team Names on Moodle:** `Wednesday 25/11/2026 at 11:59 pm` — Submit names of the project team members on the Moodle website.
  2. **Zip File on Moodle:** `Friday 18/12/2026 at 11:59 pm` — Submit a Zip file containing:
     - Project source code.
     - Project documentation including **implementation details** and **screenshots** about the developed systems.
     - A **demonstration video** to show the developed systems' functions.
  3. **Team Contribution & Face-to-Face Discussion:** `From 19/12/2026 to 23/12/2026`
     - *Note:* Each student in the team should implement a part in the project.
     - *Project Discussion:* Attend a mandatory Face-to-Face discussion in the center (mandatory to get a grade).

---

## 2. Word-by-Word Requirement Breakdown vs. Current Project

### 2.1 Team & Language Constraints
| Requirement Clause | Meaning | Current Status in `DualSync-IPC` | Verdict |
|---|---|---|---|
| **5 students in each project team** | Exactly 5 team members registered and participating. | `README.md` lists 5 members: Ahmed Harby Makawy, Andro Emil Nasry, Ahmed Ali Ahmed, Ahmed Saber Ahmed, Fatma Ahmed Mohamed. | ✅ Complete (verify Moodle registration was submitted by 25/11/2026) |
| **Programming language: C/C++** | All core logic and GUI built in C or C++. | `system-a-sockets/` (`server.cpp`, `client.cpp`, `common.h`) and `gui/` (`main.cpp`, `mainwindow.cpp`, `mainwindow.h`, Qt6 C++) are all in C++. | ✅ Complete |
| **Each student should implement part in the project** | Every member must write/own a verifiable module for the oral defense. | Documented in `README.md`: **Ahmed Harby Makawy** (Team Leader - Core Architecture & Sockets), **Ahmed Ali Ahmed** (Sockets), **Andro Emil Nasry** (Shared Memory), **Ahmed Saber Ahmed** (Shared Memory), **Fatma Ahmed Mohamed** (Qt6 GUI). | ✅ Complete |

---

### 2.2 Core Functional Requirement: *"Implement two chat systems (i.e. users can send messages to each other)"*
- **"two chat systems"**: Both communication engines are now implemented and integrated into the Qt GUI (`system-a-sockets/` and `system-b-shm/`).
- **"users can send messages to each other"**: This explicitly means **bidirectional user-to-user messaging** (User 1 sends a message and User 2 receives/sees it, and vice versa).
  - **Resolved for System A (verified 2026-12-14, commit `87ed558`):** `server.cpp` now keeps a `std::vector<int> clients` guarded by `std::mutex` and broadcasts every received message to all other connected sockets. `client.cpp` starts a detached `receive_loop` thread that prints incoming messages while the main loop reads input. In a local two-client test, `bob` sent `hello from bob` and it appeared in `alice`'s terminal without Alice typing anything.
  - **Hardening applied (verified 2026-12-15, `g++ -std=c++17 -pthread -Wall -Wextra` clean):**
    - Client input loop now checks `getline` and stops on EOF; verified the server logged 3 lines instead of the earlier 79,714 flood.
    - Messages use newline-delimited framing with partial-read reassembly in server, CLI client and GUI; verified a burst of 5 messages arrived intact and in order.
    - `SIGPIPE` is ignored in server, client and GUI and all sends use `MSG_NOSIGNAL`; verified the server stayed alive after a client was killed mid-broadcast.
    - `SO_REUSEADDR` is set on the server socket; verified immediate restart works while connections remain in `TIME_WAIT`.
    - `inet_pton` result is validated (invalid IP is rejected with a clear message).

---

### 2.3 Way A: *"Using Sockets and Multithreading"*
> *Hint: "the users of this chat system can be on the same machine but we need them also on different machines and communicate through the network"*

| Technical Element | Current Implementation | What Is Missing / Needs Fix |
|---|---|---|
| **TCP Sockets** | `server.cpp` uses `socket()` (+`SO_REUSEADDR`), `bind()`, `listen()`, `accept()`, `read()`, `send(..., MSG_NOSIGNAL)`, `close()`; newline-delimited framing reassembles lines. `client.cpp` uses `socket()`, `inet_pton()` (validated), `connect()`, `send(..., MSG_NOSIGNAL)`, framed `read()`, `close()`. | Complete. |
| **Multithreading** | `server.cpp` spawns `std::thread(handle_client, client_fd).detach()` per client and uses a mutex-protected `clients` vector for broadcast. `client.cpp` runs a dedicated `receive_loop` thread alongside the send loop; input loop stops cleanly on EOF. | Complete. |
| **Same-machine & Different-machines over network** | `server.cpp` binds to `INADDR_ANY`; `client.cpp` prompts for `Server IP (Enter = 127.0.0.1)`; `gui/mainwindow.cpp` includes `serverIpInput` (default `127.0.0.1`). | Test between two different physical/virtual machines over the network and capture screenshots. |

---

### 2.4 Way B: *"Using Shared-Memory and Synchronization (e.g. Semaphores)"*
> *Hint: "the users of this chat system can be on the same machine"*

| Technical Element | Current Implementation | What Is Missing / Needs Fix |
|---|---|---|
| **Shared Memory** | Implemented in `system-b-shm/shm_common.h` and `system-b-shm/shm_chat.cpp` using POSIX `shm_open`, `ftruncate`, `mmap`, and a 64-slot ring buffer (`ChatMemory` with `sender_pid`). | Complete (verified locally in CLI and GUI). |
| **Synchronization (Semaphores)** | Implemented using POSIX named semaphore (`sem_open("/dualsync_sem", ...)`, `sem_timedwait`/`sem_post` helpers in `shm_common.h`) guarding every read/write on `ChatMemory`. A stale lock left by a dead process is recovered after a 3-second timeout instead of blocking forever. | Complete (verified stale-lock recovery). |
| **Two-way local chat** | Multiple processes/GUI windows on the same machine read and write concurrently without race conditions. `active_users` tracks attached processes; the last one out unlinks the shared memory and semaphore (`shm_unlink`/`sem_unlink`). Verified two-way exchange between two CLI processes and, on 2026-12-16, between two real Qt6 windows captured offscreen, with a clean `/dev/shm`. | Complete. |

---

### 2.5 Simple Graphical User Interface (GUI)
> *"with a simple graphical user interface (GUI)"*

- **What Exists & Works (`gui/`):**
  - `gui/CMakeLists.txt`: Qt6 Widgets application (`OS_Chat_System`).
  - `gui/mainwindow.ui`, `gui/mainwindow.h`, `gui/mainwindow.cpp`:
    - Mode selector (`communicationModeComboBox`: `"Socket"` and `"Shared Memory"`).
    - `usernameInput`, `serverIpInput` (enabled for `"Socket"` mode), `connectButton`, `disconnectButton`, `connectionStatusLabel`.
    - `chatDisplay` (`QTextEdit`, read-only), `messageInput` (`QLineEdit`), `sendButton` (`QPushButton`).
    - **Socket mode wired:** Connects via POSIX TCP (`::socket`, `::connect`, `::send`, `::read`) with `recvThread` updating `chatDisplay` via `QMetaObject::invokeMethod(..., Qt::QueuedConnection)`.
    - **Shared Memory mode wired:** Connects via POSIX `shm_open`, `mmap`, and `sem_open`/`sem_timedwait`/`sem_post` (`system-b-shm/shm_common.h`) with `shmThread` updating `chatDisplay` via `QMetaObject::invokeMethod(..., Qt::QueuedConnection)`; disconnect releases the attach count and cleans up when last.
- **Remaining UI Note (Optional):**
  - `modeLabel` (`150` px width) slightly clips `"Communication Method"`; widening to `165` px is optional.

---

### 2.6 Moodle Submission Deliverables (Due: Friday, 18/12/2026 at 11:59 PM)
1. **Project source code (in Zip):**
   - Clean, compilable C/C++ source for System A, System B, and the Qt6 GUI. The submission archive excludes `.git`, build output, compiled `*.out` binaries, logs, and `:Zone.Identifier` metadata files.
2. **Project documentation (implementation details + screenshots):**
   - `README.md` (architecture, build/run steps, team roles), `docs/REQUIREMENTS_AND_GAP_ANALYSIS.md`, Arabic review `docs/requirements-review.ar.md`, architecture diagrams under `docs/diagrams/`, and the English presentation deck `docs/presentation/DualSync-IPC_Presentation.pdf`.
   - Four live preview slides in `docs/screenshots/` composed from real captured runs:
     - `socket_cli_demo.png` — System A CLI (server + two clients).
     - `socket_gui_two_way.png` — System A Qt6 GUI in two Socket-mode windows.
     - `shm_cli_demo.png` — System B CLI (two processes, no server).
     - `shm_gui_two_way.png` — System B Qt6 GUI in two Shared Memory windows.
   - Superseded captures (`review-socket.png`, `review-shared-memory.png`, `socket_chat_demo.jpg`) are retained under `docs/screenshots/archive/`.
   - **Still pending:** a live cross-machine LAN screenshot from two different physical/virtual machines.
3. **Demonstration video:**
   - Complete: `docs/video/DualSync-IPC_Demo.mp4` — 3:46.5, 1920×1080, 30 fps, clear English narration, 51 burned-in English caption cues, original synthesized score. Demo chats use the team members' first names with casual American English chat slang/abbreviations (`hru`, `wbu?`, `ngl`, `fr`, `cya`).
   - Covers both architectures, real captured CLI + Qt6 GUI two-way sessions for System A and System B, engineering hardening, and run instructions.
   - Companion files: `docs/video/README.md` (production notes and limitations), `STORYBOARD.md`, `NARRATION.md`, `DualSync-IPC_Demo.srt`, `thumbnail.png`.
   - The video shows same-machine runs only and explicitly notes that the two-machine LAN test was not performed.

---

## 3. Master Index / Completion Checklist (الفهرس النهائي)

**Legend:** `✅` Completed | `⚠️` Partially Completed | `❌` Missing / Not Started

1. **Administrative & Team Setup**
   - [✅] Team of 5 students formed (`README.md`)
   - [⚠️] Confirm all 5 names were submitted on Moodle *(Deadline was 25/11/2026)*
   - [✅] Team member module ownership documented in `README.md` (for Face-to-Face discussion)

2. **Programming Language & Core Structure**
   - [✅] C/C++ implementation (`system-a-sockets/`, `system-b-shm/`, `gui/`)
   - [✅] `docs/` contains official specification PDF (`Operating Systems_Project_Fall 2026-2027.pdf`)

3. **System A — Sockets & Multithreading**
   - [✅] TCP Socket Server (`socket`, `bind`, `listen`, `accept`) & multi-threaded `handle_client` (`system-a-sockets/server.cpp`)
   - [✅] TCP Socket Client connection & sending (`system-a-sockets/client.cpp`)
   - [✅] Server-side message broadcast/relay (`std::mutex` + active client list) so users chat **with each other** (verified locally)
   - [✅] Client-side receive thread so clients read incoming messages concurrently
   - [🟡] Configurable Server IP (added to CLI & GUI; two-machine network test pending)
   - [✅] Client input loop exits cleanly on EOF (verified: no flood, server logged 3 lines)
   - [✅] Newline-delimited framing, `SIGPIPE`/`MSG_NOSIGNAL` handling, `SO_REUSEADDR`, IP validation (verified)

4. **System B — Shared Memory & Synchronization**
   - [✅] `system-b-shm/` directory and implementation (`shm_common.h`, `shm_chat.cpp`)
   - [✅] Shared Memory segment (`shm_open`, `ftruncate`, `mmap`) for message exchange on the same machine
   - [✅] Synchronization via POSIX Semaphores (`sem_open`, `sem_timedwait`/`sem_post`) with stale-lock recovery and cleanup on last exit (`shm_unlink`/`sem_unlink`)
   - [✅] Bidirectional local chat verified in CLI and GUI + clean `munmap`/`close`/`sem_close` teardown

5. **Simple Graphical User Interface (GUI)**
   - [✅] Qt6 C++ GUI layout & controls (`gui/mainwindow.ui`, `gui/mainwindow.cpp`, `gui/CMakeLists.txt`)
   - [✅] Server IP input control (`serverIpInput`) for networked Socket mode
   - [✅] GUI `"Socket"` mode connected to System A backend (send + live receive thread)
   - [✅] GUI `"Shared Memory"` mode connected to System B backend (send + live receive thread)

6. **Documentation, Screenshots, Video & Zip Submission (Due: 18/12/2026)**
   - [✅] System A and System B diagrams & architecture documentation updated in `README.md`
   - [✅] Live CLI + GUI preview slides in `docs/screenshots/` generated from real captures; superseded captures moved to `docs/screenshots/archive/` (cross-machine LAN screenshot remains pending and is tracked above)
   - [✅] English presentation deck (`docs/presentation/DualSync-IPC_Presentation.pdf`, 7 slides)
   - [✅] Demonstration video — `docs/video/DualSync-IPC_Demo.mp4` (3:46.5, 1080p, English narration, 51 cues) with SRT, storyboard, narration, and production notes
   - [✅] Clean ZIP package built from the repository and verified by extracting and rebuilding the sources in a clean directory + preparation for Face-to-Face discussion (`19/12/2026 – 23/12/2026`)
   - [❓] Upload the ZIP to Moodle before 18/12/2026 11:59 PM (team action)
