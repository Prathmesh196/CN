# Experiment 10: TCP Hello (Client-Server Greeting)

## 1. Aim

To establish a TCP client-server connection on port 54002 and exchange bidirectional greeting messages between the client and the server.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54002 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | TCP server listening on port 54002. Accepts one client, prints the greeting received from the client, and sends back Hello Client! Greetings from Server. |
| **client.cpp** | TCP client connecting to 127.0.0.1:54002. Prompts the user for a greeting message, sends it to the server, and displays the server's reply. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_10_TCP_Hello** and run:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the server first, then start the client.

**Terminal 1 – Server (Start First)**

```powershell
.\server.exe
```

The server displays **Server waiting for client...** and listens on port 54002.

**Terminal 2 – Client (Start Second)**

```powershell
.\client.exe
```

1. When prompted with **Enter greeting message:**, type a greeting (for example, Hello Server!) and press **Enter**.
2. The server receives and displays the message, then replies with **Hello Client! Greetings from Server.**.
3. Both programs close their sockets and terminate automatically.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54002 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54002 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54002** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **server.exe** in Terminal 1, then run **client.exe** in Terminal 2 and enter a greeting message.
5. Click **Stop capturing packets**.
6. Enter **tcp.port == 54002** in the **Display Filter** bar and press **Enter**.
7. Inspect the captured packets:
   - Verify the TCP 3-way handshake (**SYN**, **SYN-ACK**, **ACK**).
   - Expand **Transmission Control Protocol**, then **TCP payload** on the **[PSH, ACK]** packets to inspect the client greeting and server reply strings.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
Server waiting for client...
Client connected!
Client says: Hello Server!
Greeting sent to client.
```

**Terminal 2 – Client**

```text
Connected to server!
Enter greeting message: Hello Server!
Greeting sent to server.
Server says: Hello Client! Greetings from Server.
```

## 8. Troubleshooting

- **Connection failed. Start server first.:** Run server.exe before launching client.exe.
- **Bind failed.:** Port 54002 is already in use by another running process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **tcp port 54002** are selected.

## 9. Result

Successfully established a TCP socket connection on port 54002, exchanged greeting messages between client and server, and inspected the TCP handshake and payloads in Wireshark.
