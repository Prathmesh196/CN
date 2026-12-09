# Experiment 18: TCP Multithreaded Chat Server and Client

## 1. Aim

To implement a multi-client real-time chat application over TCP using C++ **std::thread** and **std::mutex**, where a central server accepts concurrent clients and broadcasts incoming messages to every connected participant.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++ with C++11 or newer thread support) |
| **Libraries** | Windows Sockets 2 (ws2_32), C++ thread and mutex |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54010 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | Multithreaded TCP chat server listening on port 54010. Spawns a detached thread (**handleClient**) per connected client, guards the shared client list with **clientsMutex**, and broadcasts newline-terminated messages to all clients. |
| **client.cpp** | Multithreaded TCP chat client connecting to 127.0.0.1:54010. Prompts for a username, runs a background **receiverThread** to print incoming broadcasts, and reads outgoing messages until **/exit** is typed. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_18_TCP_Multithreaded_Chat** and run:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the server first, then launch two or more client terminals to test multi-client broadcasting.

**Terminal 1 – Server (Start First)**

```powershell
.\server.exe
```

The server displays **TCP Chat Server Started!** and **Waiting for clients on port 54010...**.

**Terminal 2 – Client 1 (Start Second)**

```powershell
.\client.exe
```

**Terminal 3 – Client 2 (Recommended for Broadcasting Test)**

```powershell
.\client.exe
```

1. In each client terminal, enter a username at **Enter your username:** and press **Enter**.
2. Type any message at **You:** and press **Enter**; the server broadcasts **username: message** to all connected clients.
3. Type **/exit** in a client terminal to disconnect cleanly. The server displays **A client disconnected.** and broadcasts **A client has left the chat.** to remaining clients.
4. Press **Ctrl + C** in Terminal 1 to stop server.exe when finished.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54010 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54010 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54010** in the **Capture Filter** box and click **Start capturing packets**.
4. Start **server.exe** in Terminal 1, connect two **client.exe** instances in Terminals 2 and 3, exchange chat messages, and type **/exit** on the clients.
5. Click **Stop capturing packets**.
6. Enter **tcp.port == 54010** in the **Display Filter** bar and press **Enter**.
7. Inspect the packets:
   - Observe separate TCP streams for each client (distinguished by each client's ephemeral source port).
   - Expand **Transmission Control Protocol**, then **TCP payload** on **[PSH, ACK]** packets to view messages sent from one client to port 54010 and broadcast from port 54010 to every connected client.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
TCP Chat Server Started!
Waiting for clients on port 54010...
New client connected!
New client connected!
Alice: Hello everyone!
Bob: Hi Alice!
A client disconnected.
```

**Terminal 2 – Client 1 (Alice)**

```text
Connected to TCP Chat Server!
Enter your username: Alice

Chat started!
Type /exit to leave the chat.

You: Hello everyone!

Alice: Hello everyone!
You: 
Bob: Hi Alice!
You: /exit
Chat client closed.
```

## 8. Troubleshooting

- **Connection failed. Start the server first.:** Launch server.exe before starting any client.exe terminal.
- **Bind failed.:** Port 54010 is already occupied by another process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **tcp port 54010** are selected.

## 9. Result

Successfully implemented a multithreaded TCP chat server and client on port 54010 supporting concurrent connections, real-time broadcasting, and clean client exit handling.
