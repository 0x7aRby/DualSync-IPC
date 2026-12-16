# DualSync-IPC — Demo Video Production Notes

| Property | Value |
|---|---|
| File | [`DualSync-IPC_Demo.mp4`](DualSync-IPC_Demo.mp4) (15.0 MB) |
| Runtime | **3:46.5** (226.5 s) |
| Video | 1920×1080, 30 fps, H.264 High, yuv420p, progressive |
| Audio | AAC-LC, 48 kHz stereo, ~194 kb/s |
| Narration | Clear English — Piper neural TTS `en_US-ryan-high` (22.05 kHz mono tracks resampled to 48 kHz in the mix) |
| Captions | 51 English cues, burned in and exported as [`DualSync-IPC_Demo.srt`](DualSync-IPC_Demo.srt) |
| On-screen language | English narration, captions, technical headings, GUI, and terminal content |
| Score / SFX | Original music and transition / UI sounds synthesized in Python (numpy) |
| Thumbnail | [`thumbnail.png`](thumbnail.png) |

## Scene list

The full timing, visual description, and narration script are in [`STORYBOARD.md`](STORYBOARD.md) and [`NARRATION.md`](NARRATION.md).

| # | Start | Scene | Type |
|---|---|---|---|
| 01 | 0:00.0 | Cold open / title | Motion graphics |
| 02 | 0:17.0 | Roadmap | Motion graphics |
| 03 | 0:31.5 | System A — Sockets + multithreading architecture | Animated diagram |
| 04 | 0:51.6 | Live demo 01 — Socket CLI | Real captured terminal session |
| 05 | 1:15.4 | Live demo 02 — Socket Qt6 GUI | Real captured GUI frames |
| 06 | 1:41.0 | System B — Shared memory + semaphores architecture | Animated diagram |
| 07 | 2:04.6 | Live demo 03 — Shared-memory CLI | Real captured terminal session + explanatory monitor |
| 08 | 2:26.6 | Live demo 04 — Shared-memory Qt6 GUI | Real captured GUI frames |
| 09 | 2:53.2 | Engineering hardening | Motion graphics |
| 10 | 3:18.3 | How to run (same machine and LAN) | Motion graphics |
| 11 | 3:32.3 | Team & outro | Motion graphics |

## What is real capture vs. post-production

**Real captured input**

- **CLI sessions (scenes 04 and 07):** transcripts come from live runs of the compiled `system-a-sockets/server.out` + `client.out` binaries (server + `Harby` + `Ali`) and `system-b-shm/shm_chat.out` (`Andro` + `Saber`), run under `stdbuf -oL -eL` so prompts and replies flushed in order. The captured socket session lasted 6.19 s and the shared-memory session 5.87 s, each with verified two-way delivery; the shared-memory run also left no `/dev/shm` objects behind.
- **GUI sessions (scenes 05 and 08):** raw frames were captured offscreen (`QT_QPA_PLATFORM=offscreen`) from two real instances of the compiled `gui/build/OS_Chat_System` (`MainWindow`) binary per mode, connected on `127.0.0.1` (Socket mode, with `server.out` running) or attached to `/dev/shm/dualsync_shm` (Shared Memory mode). Socket mode captured 24.2 s (379 frames per side, `Harby` and `Fatma`); Shared Memory mode captured 25.1 s (393 frames per side, `Andro` and `Fatma`). The frames were not mocked or hand-drawn.

**Chat content**

- The demo chats use the team members' first names as usernames — `Harby`, `Ali`, `Fatma` (Socket), and `Andro`, `Saber`, `Fatma` (Shared Memory) — with casual American English slang and text abbreviations (`hru`, `wbu?`, `ngl`, `fr`, `cya`, `lol`, `no cap`).
- The narration, burned-in caption pills, SRT, technical headings, Qt6 window text, and terminal output are in English. Demo messages use casual American English and abbreviations such as `hru`, `wbu?`, `ngl`, `fr`, `cya`, and `lol`.
- All messages and timings shown are the actual captured exchanges; the captured sessions were retimed (not reworded) around the narration beats.

**Post-production treatment**

- CLI captures replay faster than real time in the montage (socket 3.6×, shared-memory 3.5×) with an animated typing/cursor layer and protocol-aware formatting; a `replay ×N` strip and the agent-typed timeline are burned into the terminal panels.
- GUI captures are shown in styled window frames with a synthetic cursor overlay, zoom/highlight accents, and section headers.
- The ring-buffer/semaphore monitor in scene 07 and the architecture animations in scenes 03 and 06 are explanatory visualizations built from the implementation's constants (64-slot ring buffer, `sender_pid`, named semaphore, last-user cleanup). They are diagrams, not screen recordings.
- The score, whooshes, sub drops, and send/receive UI blips are synthesized and placed on the timeline; the narration track is side-chain ducked under the music.

## Known scope and limitations

- All demonstrations were captured on a **single machine** (Ubuntu under WSL): Socket mode uses loopback `127.0.0.1:8080`, and Shared Memory mode is same-machine by design.
- A real two-machine LAN test of Socket mode was **not** performed for this video. The configurable `Server IP` field and `INADDR_ANY` bind are shown as implemented, without claiming a completed cross-machine run.
- The chat demo usernames are the team members' first names; full names and roles appear in the closing credits and project `README.md`.
- The English narration is synthesized with Piper neural TTS (`en_US-ryan-high`); English caption pills are rendered left-to-right in a bold sans-serif font.

## Related deliverables

- [`../../docs/screenshots/`](../screenshots/) — four preview slides built from the same real captures
- [`../presentation/DualSync-IPC_Presentation.pdf`](../presentation/DualSync-IPC_Presentation.pdf) — companion English presentation deck
- [`../REQUIREMENTS_AND_GAP_ANALYSIS.md`](../REQUIREMENTS_AND_GAP_ANALYSIS.md) and [`../requirements-review.ar.md`](../requirements-review.ar.md) — requirements audit and submission checklist
