# Experiment 13: Reliable UDP File Transfer

## 1. Aim

To implement reliable file transfer over connectionless UDP using an application-layer Stop-and-Wait ARQ protocol with metadata acknowledgement (M/K), 4-byte sequence numbers (D/A), 1024-byte chunks, and timeout-based retransmissions.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | UDP (AF_INET, SOCK_DGRAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54009 |
| **Protocol Parameters** | Chunk Size 1024 bytes, Max Retries 10, Timeout 1500 ms |
| **Additional Files** | sample.txt (or another input file to transfer) |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | UDP receiver bound continuously to port 54009. Accepts metadata packet M, sends 1-byte K acknowledgement, receives in-order D data packets, writes payload to **received_filename**, and sends 5-byte A plus sequence-number ACKs. |
| **sender.cpp** | UDP sender targeting 127.0.0.1:54009. Prompts for a file path, transmits metadata packet M, waits for K, and sends 1024-byte data packets D with up to 10 retries per packet. |
| **sample.txt** | Sample input file provided in the folder. |
| **received_sample.txt** | Output file written by receiver.exe when sample.txt is transferred. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_13_UDP_FileTransfer** and run:

```bash
g++ receiver.cpp -o receiver.exe -lws2_32
g++ sender.cpp -o sender.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the receiver first, then start the sender.

**Terminal 1 – Receiver (Start First)**

```powershell
.\receiver.exe
```

The receiver prints **UDP file receiver is waiting...** and stays running for transfers.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. When prompted with **Enter file path to transfer:**, type **sample.txt** (or another file path without quotes) and press **Enter**.
2. The sender transmits metadata packet M and waits for the K acknowledgement.
3. It then sends numbered 1024-byte data packets (sequence 0, 1, ...) and waits for each 5-byte A acknowledgement.
4. sender.exe exits automatically after transfer completes. Press **Ctrl + C** in Terminal 1 to stop receiver.exe.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | udp port 54009 | Applied **before** starting capture |
| **Display Filter** | udp.port == 54009 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **udp port 54009** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2 with **sample.txt**.
5. Click **Stop capturing packets**.
6. Enter **udp.port == 54009** in the **Display Filter** bar and press **Enter**.
7. Inspect the UDP datagrams:
   - Expand **User Datagram Protocol**, then **Data**.
   - First packet begins with hex **4d** (ASCII M), followed by 2-byte filename length, filename, and 8-byte file size; reply is 1 byte **4b** (ASCII K).
   - Subsequent data packets begin with **44** (ASCII D) plus 4-byte sequence number plus file chunk, each followed by a 5-byte ACK starting with **41** (ASCII A).
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Receiver**

```text
UDP file receiver is waiting...

Client connected through UDP.
Receiving: sample.txt
File size: 27 bytes
Received 27 / 27 bytes
File received successfully!
Saved as: received_sample.txt
```

**Terminal 2 – Sender**

```text
Enter file path to transfer: sample.txt
File: sample.txt
Size: 27 bytes

Sending file information...
File information acknowledged.

Sending packet 0
Transferred 27 / 27 bytes

File sent successfully!
```

## 8. Troubleshooting

- **Could not open file.:** Ensure the file exists and do not enter surrounding quotes around the path.
- **Receiver did not acknowledge file information.:** Start receiver.exe before sender.exe.
- **Bind failed.:** Port 54009 is already in use by another receiver.exe process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **udp port 54009** are selected.

## 9. Result

Successfully transferred sample.txt reliably over UDP on port 54009 using Stop-and-Wait metadata and sequence acknowledgements, saving the reconstructed output as received_sample.txt.
