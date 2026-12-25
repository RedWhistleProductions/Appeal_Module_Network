# LAN utility APIs (version 1)

The SDL2 Network plugin implements cancellable background operations used by
Browser and Chatroom. `Network Utilities_Version` returns `1`. Old generic
HTTP/ECHO/CHAT/APPEAL commands remain available. None of these utility APIs start
HTTP, HTTPS or remote script execution services.

## Read-only folder sharing

- `Share_Start Folder Port Access_Code` -> 1/0. Share an existing folder on IPv4
  TCP, bound to all local interfaces. The code must contain 8–128 UTF-8 bytes.
- `Share_Stop` -> stop accepting requests, cancel the active request and join
  the worker.
- `Share_Value State|Status|Error|Busy|Folder` -> current server state/status.
- `Remote_List IPv4 Port Code Relative_Path` -> 1 if a request was started, 0 if
  another client operation is active. Use `""` for the shared root.
- `Remote_Value State|Status|Error|Busy|Bytes|Total|Progress` -> strings. Progress
  is an integer percentage. States include IDLE, CONNECTING, LIST_READY,
  DOWNLOADING, COMPLETE, ERROR and CANCELLED.
- `Remote_Items` -> pipe-separated GUI list labels; labels contain hidden unique
  IDs for ImGui. Do not use a label as a file path.
- `Remote_Entry Index Name|Path|Type|Size` -> metadata from the last successful
  listing; Type is Folder or File, Size is decimal bytes. Indices are zero-based.
- `Remote_Directory` / `Remote_Parent` -> current relative directory / its parent.
- `Remote_Download IPv4 Port Code Relative_Path Local_File` -> start a download.
  The local parent folder must exist. Existing files/symlinks are never replaced.
- `Remote_Cancel` -> cancel and join the client worker; failed/partial downloads
  are removed. Stop/cancel are also called when the plugin unloads.

List and download operations return immediately; poll `Remote_Value Busy` or
State from the UI loop. Connection timeout is five seconds; a peer making no
I/O progress times out after thirty seconds. Transfers are streamed in 64 KiB
chunks, limited to 8 GiB, with a SHA-256 trailer and receiver acknowledgement.
The download appears at its final name only after hash verification. Publication
uses a no-overwrite move/link, so a destination created during transfer is also
preserved. Sharing permits L/G requests only, rejects absolute/parent/symlink
paths, and bounds request fields and directory listings. Portable filenames are
required. These checks do not provide TLS: contents and access codes are plain
TCP and should be used only on a trusted LAN.

## Chat

- `Chat_Host Port Display_Name` -> start a room and asynchronously join it.
- `Chat_Join IPv4 Port Display_Name` -> asynchronously connect to another room.
- `Chat_Send Text` -> 1 if a nonempty, single-line message was queued; 0 otherwise.
- `Chat_Value State|Status|Error|Busy` -> connection state/status. CONNECTED means
  messages can be queued; ERROR includes refusal, disconnect and timeout errors.
- `Chat_Log` -> bounded UTF-8 transcript (latest 200 lines).
- `Chat_Close` -> cancel the connection and stop an owned room listener.

Hosting opens only one IPv4 chat listener, supports 32 connections, frames
messages by newlines and maintains bounded nonblocking per-peer output queues.
A slow recipient cannot block the room or its shutdown. Names are limited to
32 bytes and messages to 4000 bytes, excluding the name prefix. A queued send
is not a delivery acknowledgement: the sender sees its message when the room
broadcasts it back. No authentication, encryption or persistence is provided.

These APIs belong to the Network module/plugin; UI and workflow remain Appeal
scripts in `Apps/Utility/Browser` and `Apps/Utility/Chatroom`.
