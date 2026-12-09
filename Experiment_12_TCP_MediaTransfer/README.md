# Experiment 12: TCP Media File Transfer

## 1. Aim

To transfer binary audio or video files from a TCP client to a TCP server using a 2-byte filename length header, filename, 8-byte file size header, and 64 KB (65536-byte) chunked streaming.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54008 |
| **Additional Files** | Any local audio, video, or binary file (filename up to 255 characters) |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | TCP server listening continuously on port 54008. Reads the 2-byte filename length, filename (stripping directory paths), and 8-byte file size, then receives 65536-byte chunks and saves the file as **received_filename**. |
| **client.cpp** | TCP client connecting to 127.0.0.1:54008. Prompts for a media file path, sends the metadata headers and binary file chunks, and exits upon completion. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_12_TCP_MediaTransfer** and run:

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

The server prints **Media transfer server is waiting...** and runs in a continuous loop accepting client connections.

**Terminal 2 – Client (Start Second)**

```powershell
.\client.exe
```

1. When prompted with **Enter audio/video file path:**, enter the filename (if in the current directory) or the full file path **without quotation marks** and press **Enter**.
2. The client loads the file, connects to 127.0.0.1:54008, and streams the binary data in 65536-byte chunks.
3. The server saves the received file as **received_filename** inside the server directory.
4. client.exe exits automatically after transfer. Press **Ctrl + C** in Terminal 1 to stop server.exe when done.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54008 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54008 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54008** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **server.exe** in Terminal 1, then run **client.exe** in Terminal 2 and transfer a media file.
5. Click **Stop capturing packets**.
6. Enter **tcp.port == 54008** in the **Display Filter** bar and press **Enter**.
7. Inspect the packets:
   - Examine the initial **[PSH, ACK]** segment containing the 2-byte filename length, filename string, and 8-byte file size, followed by bulk TCP segments carrying the binary media payload.
   - Expand **Transmission Control Protocol**, then **TCP payload** to inspect segment lengths and sequence/acknowledgement numbers.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
Media transfer server is waiting...

Client connected!
File name: video.mp4
File size: 2048000 bytes
File received successfully!
Saved as: received_video.mp4
```

**Terminal 2 – Client**

```text
Enter audio/video file path: video.mp4
File loaded successfully.
File name: video.mp4
File size: 2048000 bytes
Connected to server!
File sent successfully!
```

## 8. Troubleshooting

- **Could not open the selected file.:** Verify the file path and make sure **no quotation marks** surround the path.
- **Connection failed. Start the server first.:** Run server.exe before client.exe.
- **Bind failed.:** Port 54008 is already in use; close any running server.exe instance.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **tcp port 54008** are selected.

## 9. Result

Successfully transferred a binary media file over TCP on port 54008 and reconstructed it on the server as received_filename.
