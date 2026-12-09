# Experiment 10: TCP File Transfer

## 1. Aim

To transfer a text file (sample.txt) from a TCP client to a TCP server using an 8-byte file-size header followed by the file payload, and save the received file as received_file.txt.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54003 |
| **Additional Files** | sample.txt in the client working directory |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | TCP server listening on port 54003. Reads the 8-byte big-endian file size header, receives the exact payload length, and writes the data to received_file.txt. |
| **client.cpp** | TCP client connecting to 127.0.0.1:54003. Reads sample.txt in binary mode, sends the 8-byte size header, and transmits the file contents. |
| **sample.txt** | Input text file transferred from the client to the server. |
| **received_file.txt** | Output file created by server.exe after receiving the file. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_10_TCP_File_Transfer** and run:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the server first, then run the client from the directory containing sample.txt.

**Terminal 1 – Server (Start First)**

```powershell
.\server.exe
```

The server displays **Server waiting for client...** and listens on port 54003.

**Terminal 2 – Client (Start Second)**

```powershell
.\client.exe
```

1. No user input is required; client.exe automatically reads sample.txt from the current directory.
2. The client sends the 8-byte file size header followed by the contents of sample.txt.
3. The server saves the received data as **received_file.txt**.
4. Both programs close their sockets and exit automatically after completion.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54003 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54003 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54003** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **server.exe** in Terminal 1, then run **client.exe** in Terminal 2.
5. After both exit, click **Stop capturing packets**.
6. Enter **tcp.port == 54003** in the **Display Filter** bar and press **Enter**.
7. Inspect the captured packets:
   - Observe the TCP 3-way handshake (**SYN**, **SYN-ACK**, **ACK**).
   - Select the **[PSH, ACK]** packets sent to port 54003 and expand **Transmission Control Protocol**, then **TCP payload** (or right-click and choose **Follow**, then **TCP Stream**) to inspect the 8-byte header and the text of sample.txt.
   - Observe the **FIN, ACK** connection termination.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
Server waiting for client...
Client connected!
File size: 132 bytes
File received successfully!
Saved as received_file.txt
```

**Terminal 2 – Client**

```text
File loaded successfully.
File size: 132 bytes
Connected to server!
File sent successfully!
```

## 8. Troubleshooting

- **Could not open sample.txt:** Ensure you run client.exe from inside CN_Lab/Experiment_10_TCP_File_Transfer where sample.txt exists.
- **Connection failed.:** Start server.exe before running client.exe.
- **Port 54003 already in use:** Close any previous server.exe process before restarting.
- **No packets in Wireshark:** Verify **Adapter for loopback traffic capture** and **tcp port 54003** are selected.

## 9. Result

Successfully transferred sample.txt over TCP on port 54003, reconstructed the file on the server as received_file.txt, and inspected the TCP stream in Wireshark.
