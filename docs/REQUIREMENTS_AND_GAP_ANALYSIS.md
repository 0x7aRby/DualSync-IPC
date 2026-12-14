# Operating Systems Project — Requirements Analysis & Gap Audit

> **Source Document:** [`docs/Operating Systems_Project_Fall 2026-2027.pdf`](./Operating%20Systems_Project_Fall%202026-2027.pdf)  
> **Project:** DualSync-IPC (`Operating Systems` — Fall 2026–2027)  
> **Audit Date:** 2026-12-14 (Submission Deadline: **Friday, 18/12/2026 at 11:59 PM**)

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
| **Each student should implement part in the project** | Every member must write/own a verifiable module for the oral defense. | Git history shows commits from `Ahmed Harby` (System A prototype + docs) and `Fatma Ahmed` (Qt GUI shell). The other 3 members do not have attributed code/modules in the repo or `README.md` yet. | ⚠️ Partial (needs module completion & clear ownership table) |

---

### 2.2 Core Functional Requirement: *"Implement two chat systems (i.e. users can send messages to each other)"*
- **"two chat systems"**: Two complete, runnable IPC communication engines are required (System A and System B). Currently only System A has a partial prototype; `system-b-shm/` does not exist yet.
- **"users can send messages to each other"**: This explicitly means **bidirectional user-to-user messaging** (User 1 sends a message and User 2 receives/sees it, and vice versa).
  - **Resolved for System A (verified 2026-12-14, commit `87ed558`):** `server.cpp` now keeps a `std::vector<int> clients` guarded by `std::mutex` and broadcasts every received message to all other connected sockets. `client.cpp` starts a detached `receive_loop` thread that prints incoming messages while the main loop reads input. In a local two-client test, `bob` sent `hello from bob` and it appeared in `alice`'s terminal without Alice typing anything.
  - **Remaining issues found in the same test/code review (System A):**
    - `client.cpp` never checks the return value of `getline(cin, msg)`; on `Ctrl+D`/closed stdin the loop re-sends at full speed. Verified: 79,714 messages reached the server in ~2 seconds — must be fixed.
    - No message framing/length prefix: TCP `read()` can split or coalesce messages.
    - `send()` is called without `MSG_NOSIGNAL` and `SIGPIPE` is not ignored; a broadcast to a just-disconnected client can terminate the server.
    - No `SO_REUSEADDR`, no validation of invalid IP in `inet_pton`, and no username tracking on the server.

---

### 2.3 Way A: *"Using Sockets and Multithreading"*
> *Hint: "the users of this chat system can be on the same machine but we need them also on different machines and communicate through the network"*

| Technical Element | Current Implementation | What Is Missing / Needs Fix |
|---|---|---|
| **TCP Sockets** | `server.cpp` uses `socket()`, `bind()`, `listen()`, `accept()`, `read()`, `send()`, `close()`. `client.cpp` uses `socket()`, `connect()`, `send()`, `read()`, `close()`. | Add `setsockopt(SO_REUSEADDR)` on server to prevent `"Bind failed (port busy)"` on restart. Handle `SIGPIPE`/use `MSG_NOSIGNAL`. Add message framing. |
| **Multithreading** | `server.cpp` spawns `std::thread(handle_client, client_fd).detach()` per client and uses a mutex-protected `clients` vector for broadcast. `client.cpp` runs a dedicated `receive_loop` thread alongside the send loop. | Working. Fix the client input loop so it exits cleanly on EOF (`getline` return check) instead of flooding the server. |
| **Same-machine & Different-machines over network** | `server.cpp` binds to `INADDR_ANY`; `client.cpp` prompts for `Server IP (Enter = 127.0.0.1)`. | Add an IP/port field to the GUI. Test between two machines/VMs/WSL+Windows over the network and capture screenshots. |

---

### 2.4 Way B: *"Using Shared-Memory and Synchronization (e.g. Semaphores)"*
> *Hint: "the users of this chat system can be on the same machine"*

| Technical Element | Current Implementation | What Is Missing / Needs Fix |
|---|---|---|
| **Shared Memory** | `README.md` references `system-b-shm/` in the directory tree, but **the folder and files do not exist**. | Create `system-b-shm/` implementing a shared memory segment (`shmget`/`shmat` or POSIX `shm_open`/`mmap`) containing a message buffer / ring buffer / slot struct so multiple local processes can exchange chat messages. |
| **Synchronization (Semaphores)** | **Not implemented.** | Add synchronization using POSIX named/unnamed semaphores (`sem_open`, `sem_wait`, `sem_post`) or System V semaphores (`semget`, `semop`) + mutex/lock semaphores to prevent race conditions and coordinate producers/consumers safely. |
| **Two-way local chat** | **Not implemented.** | Allow 2+ processes on the same machine to send and receive messages to each other cleanly, with clean teardown (`shmdt`/`shmctl` or `shm_unlink`/`sem_unlink`). |

---

### 2.5 Simple Graphical User Interface (GUI)
> *"with a simple graphical user interface (GUI)"*

- **What Exists (`gui/`):**
  - `gui/CMakeLists.txt`: Qt6 Widgets application (`OS_Chat_System`).
  - `gui/mainwindow.ui` & `gui/mainwindow.cpp`: Clean UI layout with:
    - Mode selector (`communicationModeComboBox`: `"Socket"` and `"Shared Memory"`).
    - `usernameInput`, `connectButton`, `disconnectButton`, `connectionStatusLabel`.
    - `chatDisplay` (`QTextEdit`, read-only), `messageInput` (`QLineEdit`), `sendButton` (`QPushButton`).
- **What Is Missing in `gui/`:**
  1. **No backend wiring:** Clicking `Connect` currently sets status to `"Waiting for backend"` and prints a local line (`mainwindow.cpp:198-210`). Clicking `Send` only appends HTML locally to `chatDisplay` (`mainwindow.cpp:259-270`).
  2. **No Server IP / Port input field:** Required in `"Socket"` mode so users on different machines can enter the server's IP address.
  3. **No background listener thread / Qt signal-slot bridge:** Incoming messages from Socket or Shared Memory must emit a Qt signal (e.g., `QMetaObject::invokeMethod` or worker `QThread`/`std::thread` signal) to safely update `chatDisplay` on the GUI thread.
  4. **No Shared Memory integration:** Selecting `"Shared Memory"` must attach to the System B shared-memory engine and sync messages in real time.

---

### 2.6 Moodle Submission Deliverables (Due: Friday, 18/12/2026 at 11:59 PM)
1. **Project source code (in Zip):**
   - Must include clean, compilable C/C++ source code for System A, System B, and GUI (without leftover temp files like `.tmp_extract.py`, `.tmp_streams.bin`, or `:Zone.Identifier` metadata files).
2. **Project documentation (implementation details + screenshots):**
   - Exists partially: `README.md`, `docs/diagrams/system_a_workflow.png`, `docs/diagrams/tcp-udp-socket-lifecycle.png`, `docs/screenshots/socket_chat_demo.jpg`.
   - Missing:
     - Full technical documentation covering **System A**, **System B**, and **GUI** (system calls, thread/semaphore design, data structures, build & run steps, and team member contributions).
     - Screenshots showing:
       - System A two-way chat on the same machine AND across two different machines over the network (CLI + GUI).
       - System B shared-memory chat on the same machine (CLI + GUI).
3. **Demonstration video:**
   - Not created yet. Needs to demonstrate both chat systems working end-to-end via the GUI (and network communication across machines for Sockets).

---

## 3. Master Index / Completion Checklist (الفهرس النهائي)

**Legend:** `✅` Completed | `⚠️` Partially Completed | `❌` Missing / Not Started

1. **Administrative & Team Setup**
   - [✅] Team of 5 students formed (`README.md`)
   - [⚠️] Confirm all 5 names were submitted on Moodle *(Deadline was 25/11/2026)*
   - [❌] Document exact code module implemented by each of the 5 students (for Face-to-Face discussion)

2. **Programming Language & Core Structure**
   - [✅] C/C++ implementation (`system-a-sockets/`, `gui/`)
   - [✅] `docs/` contains official specification PDF (`Operating Systems_Project_Fall 2026-2027.pdf`)

3. **System A — Sockets & Multithreading**
   - [✅] TCP Socket Server (`socket`, `bind`, `listen`, `accept`) & multi-threaded `handle_client` (`system-a-sockets/server.cpp`)
   - [✅] TCP Socket Client connection & sending (`system-a-sockets/client.cpp`)
   - [✅] Server-side message broadcast/relay (`std::mutex` + active client list) so users chat **with each other** (verified locally)
   - [✅] Client-side receive thread so clients read incoming messages concurrently
   - [🟡] Configurable Server IP (prompt added; GUI field and two-machine network test still missing)
   - [❌] Fix client EOF infinite send loop (`getline` return value unchecked — verified 79,714 msgs in ~2s)
   - [❌] Message framing, `SIGPIPE`/`MSG_NOSIGNAL` handling, `SO_REUSEADDR`

4. **System B — Shared Memory & Synchronization**
   - [❌] Create `system-b-shm/` directory and implementation
   - [❌] Shared Memory segment (`shmget`/`shmat` or `shm_open`/`mmap`) for message exchange on the same machine
   - [❌] Synchronization via Semaphores (`sem_wait`/`sem_post` or `semget`/`semop`) preventing race conditions
   - [❌] Bidirectional multi-user chat on the same machine + clean IPC cleanup

5. **Simple Graphical User Interface (GUI)**
   - [✅] Qt6 C++ GUI layout & controls (`gui/mainwindow.ui`, `gui/mainwindow.cpp`, `gui/CMakeLists.txt`)
   - [❌] Server IP & Port input controls for networked Socket mode
   - [❌] Connect GUI `"Socket"` mode to System A backend (send + live receive thread)
   - [❌] Connect GUI `"Shared Memory"` mode to System B backend (send + live receive thread)

6. **Documentation, Screenshots, Video & Zip Submission (Due: 18/12/2026)**
   - [✅] System A diagrams (`docs/diagrams/`) & initial terminal screenshot (`docs/screenshots/socket_chat_demo.jpg`)
   - [❌] Complete implementation documentation for System A (2-way), System B, GUI, and build/run guide
   - [❌] Screenshots of GUI + System A (same machine & different machines) + System B (same machine)
   - [❌] Demonstration video showing all developed systems' functions
   - [❌] Clean Zip package ready for Moodle upload + preparation for Face-to-Face discussion (`19/12/2026 – 23/12/2026`)
