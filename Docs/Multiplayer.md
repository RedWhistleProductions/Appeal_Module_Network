# Script-driven multiplayer (Game protocol v1)

The Network Module is the platform-independent script API; the SDL2 Network plugin implements the IPv4 TCP transport. Legacy echo/chat/HTTP/HTTPS/file share services are unchanged and independent. This protocol does not enable remote command execution. A host runs trusted local Appeal scripts; clients run their trusted local Appeal scripts.

## Commands
All return 1/0 unless otherwise stated. Check Game_Value Error on failure.

- Game_Version -> 1. Check before starting a session.
- Game_Host Port Join_Code -> start one server on the LAN. Code 4–128 bytes, use a long unique code.
- Game_Join Server_IPv4 Port Join_Code -> initiate a client session. Connection attempt is bounded to 5 seconds; poll until Connected.
- Game_Poll -> pump nonblocking networking, return 1 and expose one queued event or 0 if none. Call frequently even when not sending. Typical UI/game loop processes events, updates game simulation, sends snapshots, renders.
- Game_Wait Milliseconds -> same event contract, wait up to 0–1000 ms; useful for headless 16 ms server loops. It keeps pumping networking and sleeps briefly while idle.
- Game_Value Role|State|Error|Local_ID|Clients|Kind|Client|Payload|Name -> text. Role None/Server/Client; State Stopped/Listening/Connecting/Connected/Disconnected. Local_ID is the server-assigned positive client identity (0 before connecting). Clients counts authenticated connections. Kind/Client/Payload/Name refer to the current event. Polling again replaces the event.
- Game_Send_Input Text -> client queues input for server. Input event carries connection-assigned Client ID; no client-supplied player ID is accepted.
- Game_Send_Update Client_ID Text -> server queues private authoritative update for one connected peer.
- Game_Broadcast Text -> number of connected clients whose update queue accepted the payload.
- Game_Kick Client_ID -> server closes peer; a Leave event is queued.
- Game_Close -> stop host/client and release session sockets, queued events and published scripts. Also called on module/plugin unload. A send is queue acceptance, not a delivery acknowledgment; keep pumping to deliver before closing.

Server events: Join (new ID), Input (client + payload), Leave (disconnected ID). Client events: Connected (assigned ID), Update (server payload), Disconnected (reason), Script (requested name and exact source text), ScriptMissing (requested name not published).

Server game logic belongs in Appeal: assign players to authenticated connection IDs, validate inputs (allowed actions, sequence/timing/rate, current state), advance simulation and collision on the server, and send each client relevant authoritative snapshots. Predict/interpolate client-side if desired, but clients should not decide authoritative positions, inventory, damage or scores. Reconnection gets a new session ID, not an account identity. The transport supports up to 32 sockets (including unjoined connections), max 65,535 bytes per text message, 256 KiB outgoing queue per peer and 512 pending events; slow recipients cannot block the main interpreter. Full queues return failure; handle backpressure, coalesce updates in game logic, or kick slow peers. Handshake is versioned and expires after 5 seconds. TCP preserves order but is not guaranteed low latency over internet.

## Local address and port discovery

- Game_Value Local_IP returns the preferred current non-loopback IPv4 address. The default-route source address is selected using a local UDP socket route lookup (no packet sent). If there is no usable address it returns 127.0.0.1, which is only reachable on the same machine.
- Game_Value Local_IPs returns the preferred address followed by other detected usable interface IPv4 addresses, separated by commas. Multiple network cards, virtual machines and VPNs may appear; choose an address on the client's LAN.
- Game_Value Server_Port returns the active listener's TCP port, or an empty string when there is no active server.
- Game_Value Server_Endpoint returns the preferred IPv4:port for the active server; Game_Value Server_Endpoints lists all detected IPv4:port candidates. Endpoints describe local addresses, not proof that a firewall or router allows access.
- Display the host's endpoint only after Game_Host succeeds. Every client must enter the port displayed by the server, regardless of its own OS. Keep the host running while clients join. Leave firewalls enabled and permit only the intended LAN service if needed.

## Publishing scripts
- Game_Publish_Script Name Local_File.Appeal -> server reads exactly the file named by its trusted script. Names are 1–64 ASCII letters/digits/underscore/dash/dot; up to 16 scripts, bounded by the frame (about 64 KiB each). No client-selected filesystem paths.
- Game_Request_Script Name -> connected client requests one explicitly published name; poll for Script or ScriptMissing.
- Game_Save_Script New_Local_File.Appeal -> client explicitly saves the current Script event, never overwrites any existing file and never executes it. Parent directory must exist. Inspect/verify the received code before running it locally. For larger project packages use the existing authenticated LAN Share/Remote_Download APIs. The old generic APPEAL Run/Download stubs do not execute remote commands.

The join code and messages travel in plain TCP. Use only a trusted LAN; this is not public-internet-ready, not encrypted, not account authentication, not anti-cheat or production matchmaking.

## Same-script example
Run from Appeal root:
- Windows Git Bash: ./Appeal.exe Modules/Appeal_Module_Network/Network_Examples/Appeal/Examples/Network/Multiplayer_Session.Appeal
- Linux: ./Appeal Modules/Appeal_Module_Network/Network_Examples/Appeal/Examples/Network/Multiplayer_Session.Appeal

Both machines execute the same script, selected role via stdin. Server: choose Server, port (e.g. 34570), unique join code, local script path to publish (or blank), duration (0 until Ctrl+C). Client: choose Client, same port/code, server LAN IPv4, optional new .Appeal output path to retrieve shared source or blank. Client LEFT/RIGHT sends action strings; server tracks each player's X in a SQLite memory table, clamps X -10..10, sends private updated X. Unknown commands do not move the actor. Server owns state, not clients. Quit disconnects. This terminal example uses a blocking input prompt for humans; a Bananas game should poll the network every frame and use its existing controller/input module.

Regression from root: python Tests/Network_Multiplayer_Tests.py. Launches actual same-script server and two distinct Appeal client processes, checks isolated scores, invalid action, per-peer identity, split and concatenated TCP frames, invalid join code, oversized frame, forged client update, exact script transfer and no overwrite. Existing Chatroom_Tests.py and Network_Utilities_Tests.py are separate compatibility checks. Cross-machine results should be recorded separately.



Convenient manual launchers in the root checkout: bash Tests/Run_Multiplayer_Session.sh (Git Bash/Linux) or Tests/Run_Multiplayer_Session.cmd (Windows). Windows actual integration: two independent Appeal clients plus raw framing/rejection tests and script exact-byte/no-overwrite checks passed; Chatroom and LAN share/download compatibility tests passed.
