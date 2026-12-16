# DualSync-IPC — Narration Script (English)

Voice: Piper neural TTS, model `en_US-ryan-high` (22.05 kHz mono, resampled to 48 kHz in the mix).

Captions: clear English caption pills are burned into the video and exported as `DualSync-IPC_Demo.srt`.

Chat content in the live demos is in casual American English shorthand and uses the team members' names (Harby, Ali, Fatma, Andro, Saber).

## 01 · Cold open / title  ·  `0:00.0`  ·  on-screen at `0:00.6`

Welcome to DualSync I P C: a C plus plus seventeen and Q T six chat suite built around two classic inter-process communication engines: multi-threaded T C P sockets across the network, and POSIX shared memory with semaphores on a single machine.

## 02 · Roadmap  ·  `0:17.0`  ·  on-screen at `0:17.6`

In this demo, we'll exercise the networked engine from the command line and through the Q T interface, then do the same for shared memory. We'll also check the engineering details that keep both engines reliable.

## 03 · System A architecture  ·  `0:31.5`  ·  on-screen at `0:32.1`

System A is a multi-threaded T C P server. A master accept loop listens on port eight thousand eighty, and spawns a dedicated worker thread for every client. Connected sockets live in a mutex-protected list, and each worker broadcasts every complete, newline-framed message to all other clients.

## 04 · Live demo 01 — Socket CLI  ·  `0:51.6`  ·  on-screen at `0:52.2`

Here it is running: the server, with Harby and Ali connected as two separate client processes. Harby sends a greeting, and the server relays it to Ali. Ali replies, and Harby receives it instantly. A third message confirms the two-way channel, and both clients exit cleanly.

## 05 · Live demo 02 — Socket GUI  ·  `1:15.4`  ·  on-screen at `1:16.0`

The same engine is available inside the Q T six interface. Both windows connect to the local server in Socket mode. As Harby types and sends, a background receive thread delivers the message to Fatma through the interface's queued connection. Fatma replies, and Harby sees it immediately. The window stays responsive throughout.

## 06 · System B architecture  ·  `1:41.0`  ·  on-screen at `1:41.6`

System B takes a different approach for processes on the same machine: POSIX shared memory. Both processes map the same region: a ring buffer of sixty-four message slots. A named semaphore guards every read and write, so no two processes enter the critical section at once. Each slot stores the sender's process I D, so peers skip their own messages.

## 07 · Live demo 03 — SHM CLI  ·  `2:04.6`  ·  on-screen at `2:05.2`

Now two terminal processes use the shared memory chat with no server at all. Andro writes a message; Saber reads it straight from RAM. Saber replies, and Andro receives it. The last process to exit removes the shared memory segment and the semaphore, leaving the system clean.

## 08 · Live demo 04 — SHM GUI  ·  `2:26.6`  ·  on-screen at `2:27.2`

Switching the same Q T window to Shared Memory mode uses the exact same segment and semaphore as the command-line tool. Andro and Fatma connect, exchange messages, and disconnect. Both windows stay responsive, with new messages picked up on the next fifty-millisecond poll. The last window out cleans up the shared objects.

## 09 · Engineering hardening  ·  `2:53.2`  ·  on-screen at `2:53.8`

The implementation also handles the edge cases. Messages are newline-framed, so partial network reads never split or merge them. The server ignores broken pipe signals and reuses its address for instant restarts. In shared memory mode, a lock left by a dead process is recovered after a short timeout, and the last user removes both kernel objects. Each behavior was verified locally.

## 10 · How to run  ·  `3:18.3`  ·  on-screen at `3:18.9`

To run across machines, start the server on one computer, then point the client or the Q T interface to that machine's I P address. On a single computer, Shared Memory mode needs no server and no network at all.

## 11 · Team & outro  ·  `3:32.3`  ·  on-screen at `3:32.9`

DualSync I P C was built by our five-member team at Egyptian E-Learning University, supervised by Doctor Wafaa Samy and Engineer Diaa Eldin Yahya. Two engines, one interface. Thank you for watching.

