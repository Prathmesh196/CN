# Experiment 19: UDP Multithreaded Chat Server and Client

## 1. Aim

To implement a multi-client chat application over connectionless UDP using C++ **std::thread**, **std::mutex**, and **std::atomic**, featuring explicit client registration (REGISTER|), message broadcasting (MSG|), and clean exit notification (EXIT).

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++ with C++11 or newer thread support) |
| **Libraries** | Windows Sockets 2 (ws2_32), C++ thread, mutex, and atomic |
| **Network Protocol** | UDP (AF_INET, SOCK_DGRAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54011 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | UDP chat server bound to port 54011 with a 500 ms receive timeout. Runs **receiveMessages** in a separate thread to process REGISTER, MSG, and EXIT datagrams and maintain a list of registered client addresses and usernames. Main thread waits for **quit** to stop cleanly. |
| **client.cpp** | UDP chat client targeting 127.0.0.1:54011. Validates username (non-empty and without \|), sends **REGISTER\|username**, receives broadcasts in a background thread, sends **MSG\|text**, and sends **EXIT** when **/exit** is typed. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_19_UDP_Multithreaded_Chat** and run:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the server first, then launch two or more client terminals.

**Terminal 1 – Server (Start First)**

```powershell
.\server.exe
```

The server displays **UDP Chat Server Started!**, **Waiting for clients on port 54011...**, and **Type quit to stop the server.**.

**Terminal 2 – Client 1 (Start Second)**

```powershell
.\client.exe
```

**Terminal 3 – Client 2 (Recommended for Broadcasting Test)**

```powershell
.\client.exe
```

1. In each client terminal, enter a username (non-empty and without the \| character) and press **Enter**. The client sends REGISTER|username and receives a welcome message.
2. Type messages at **You:** and press **Enter** (empty messages are ignored).
3. Type **/exit** in a client terminal to send EXIT to the server and close that client.
4. Type **quit** in Terminal 1 and press **Enter** to stop server.exe cleanly.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | udp port 54011 | Applied **before** starting capture |
| **Display Filter** | udp.port == 54011 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **udp port 54011** in the **Capture Filter** box and click **Start capturing packets**.
4. Start **server.exe** in Terminal 1, connect two **client.exe** instances, exchange messages, type **/exit** in the clients, and type **quit** in the server.
5. Click **Stop capturing packets**.
6. Enter **udp.port == 54011** in the **Display Filter** bar and press **Enter**.
7. Inspect the UDP datagrams:
   - Expand **User Datagram Protocol**, then **Data**.
   - Observe **REGISTER|username**, server welcome/join broadcasts, **MSG|text** sent from clients to port 54011, broadcast **username: text** datagrams from port 54011 to each client port, and **EXIT**.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
UDP Chat Server Started!
Waiting for clients on port 54011...
Type quit to stop the server.
Alice joined the chat.
Bob joined the chat.
Alice: Hello via UDP!
Bob: Hi Alice!
Alice left the chat.
quit
UDP Chat Server stopped.
```

**Terminal 2 – Client 1 (Alice)**

```text
Enter your username: Alice
Connecting to UDP Chat Server...

UDP Chat Started!
Type /exit to leave the chat.

You: 
Welcome to the UDP chat, Alice!
You: 
Alice joined the chat.
You: 
Bob joined the chat.
You: Hello via UDP!

Alice: Hello via UDP!
You: 
Bob: Hi Alice!
You: /exit
Chat client closed.
```

## 8. Troubleshooting

- **Invalid username.:** Username was empty or contained the \| character.
- **Bind failed.:** Port 54011 is already occupied by another running server.exe.
- **Client receives no broadcasts:** Ensure server.exe was already running before client.exe sent its initial REGISTER datagram.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **udp port 54011** are selected.

## 9. Result

Successfully implemented a multithreaded UDP chat server and client on port 54011 with client registration, message broadcasting, clean /exit handling, and Wireshark packet inspection.
