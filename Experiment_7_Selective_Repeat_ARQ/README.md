# Experiment 7: Selective Repeat ARQ Protocol over UDP

## 1. Aim

To implement the Selective Repeat Sliding Window ARQ protocol over UDP with a window size of 4, out-of-order frame buffering at the receiver, individual acknowledgements, and per-frame timeout retransmission at the sender.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | UDP (AF_INET, SOCK_DGRAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54007 |
| **Protocol Parameters** | Total Frames 8 (0 to 7), Window Size 4, Timeout 2000 ms |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | UDP receiver bound to port 54007. Buffers out-of-order frames inside the receiver window, drops the first transmission of Frame 2 (DROP_FRAME_TWO = true), sends individual ACKs (**A\|receivedSeqNum**), and delivers buffered frames in order once missing frames arrive. |
| **sender.cpp** | Non-blocking UDP sender (ioctlsocket FIONBIO) targeting 127.0.0.1:54007. Tracks per-frame timestamps and acknowledgement flags, slides **base** past consecutively ACKed frames, and retransmits only timed-out frames. |

### Protocol Comparison (Experiments 5, 6, and 7)

| Protocol | Window Size | Receiver Handling of Out-of-Order Frames | Retransmission Behavior |
| :--- | :--- | :--- | :--- |
| **One-Bit ARQ (Exp 5)** | 1 | Stop-and-wait (single frame at a time) | Retransmits only the single timed-out frame |
| **Go-Back-N (Exp 6)** | 4 | Discards out-of-order frames; sends cumulative ACK | Retransmits all outstanding frames from base |
| **Selective Repeat (Exp 7)** | 4 | Buffers out-of-order frames; sends individual ACKs | Retransmits only the specific timed-out frame (Frame 2) |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_7_Selective_Repeat_ARQ** and run:

```bash
g++ receiver.cpp -o receiver.exe -lws2_32
g++ sender.cpp -o sender.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the receiver first, then start the sender. No manual input is required; frames 0 through 7 are transmitted automatically.

**Terminal 1 – Receiver (Start First)**

```powershell
.\receiver.exe
```

The receiver prints **Selective Repeat Receiver Started** and waits on port 54007.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. The sender transmits Frames 0, 1, 2, and 3.
2. The receiver delivers Frames 0 and 1, drops Frame 2, and buffers out-of-order Frame 3 while sending individual ACK **A|3**.
3. As ACKs 0 and 1 arrive, the sender advances the window and sends Frames 4 and 5, which the receiver buffers and individually ACKs.
4. After 2000 ms, **only Frame 2** times out and is selectively retransmitted.
5. Once Frame 2 arrives, the receiver delivers Frames 2, 3, 4, and 5 in order. Both programs exit automatically after all 8 frames complete.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | udp port 54007 | Applied **before** starting capture |
| **Display Filter** | udp.port == 54007 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **udp port 54007** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2.
5. Wait until both programs finish, then click **Stop capturing packets**.
6. Enter **udp.port == 54007** in the **Display Filter** bar and press **Enter**.
7. Inspect the UDP payloads:
   - Expand **User Datagram Protocol**, then **Data** on each packet.
   - Verify that **A|3**, **A|4**, and **A|5** are transmitted while Frame 2 is missing, and that **only D|2|Message_2** is retransmitted after the 2-second timeout.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Receiver (Excerpt)**

```text
Selective Repeat Receiver Started
Waiting for data frames...
...
Received Frame: D|2|Message_2
Simulating loss of Frame 2!
Frame discarded. No ACK sent.

Received Frame: D|3|Message_3
Frame 3 accepted and buffered.
Sent ACK: A|3
...
Received Frame: D|2|Message_2
Frame 2 accepted and buffered.
Sent ACK: A|2
Delivered Frame 2: Message_2
Delivered Frame 3: Message_3
Delivered Frame 4: Message_4
Delivered Frame 5: Message_5
...
All frames received and delivered in order!
```

**Terminal 2 – Sender (Excerpt)**

```text
Selective Repeat Sender Started
Window Size: 4
Total Frames: 8
Sent Frame 0
Sent Frame 1
Sent Frame 2
Sent Frame 3
Received ACK: 0
Frame 0 acknowledged.
Received ACK: 1
Frame 1 acknowledged.
Sent Frame 4
Sent Frame 5
Received ACK: 3
Frame 3 acknowledged.
Received ACK: 4
Frame 4 acknowledged.
Received ACK: 5
Frame 5 acknowledged.

Timeout for Frame 2
Sent Frame 2
Retransmitted Frame 2
Received ACK: 2
Frame 2 acknowledged.
...
All frames transmitted and acknowledged!
```

## 8. Troubleshooting

- **Bind failed.:** Port 54007 is already in use by another running receiver.exe instance.
- **Sender keeps timing out:** Ensure receiver.exe is started before sender.exe.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **udp port 54007** are selected.

## 9. Result

Successfully implemented Selective Repeat ARQ over UDP on port 54007 with out-of-order frame buffering, individual acknowledgements, and selective retransmission of only the lost Frame 2.
