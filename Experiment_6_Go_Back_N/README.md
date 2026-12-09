# Experiment 6: Go-Back-N ARQ Protocol over UDP

## 1. Aim

To implement the Go-Back-N Sliding Window ARQ protocol over UDP with a window size of 4, cumulative acknowledgements, and full-window retransmission upon timeout after simulated frame loss.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | UDP (AF_INET, SOCK_DGRAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54006 |
| **Protocol Parameters** | Total Frames 8 (0 to 7), Window Size 4, Timeout 2000 ms |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | UDP receiver bound to port 54006. Accepts frames strictly in sequence order, drops the first transmission of Frame 2 (DROP_FRAME_TWO = true), discards out-of-order frames, and sends cumulative ACKs (**A\|expectedSeqNum - 1**). |
| **sender.cpp** | UDP sender targeting 127.0.0.1:54006. Transmits up to 4 frames per window (**D\|seq\|Message_seq**), slides the window forward on cumulative ACKs, and on a 2000 ms timeout retransmits all unacknowledged frames from **base** to **nextSeqNum - 1**. |

### Protocol Comparison (Experiments 5, 6, and 7)

| Protocol | Window Size | Receiver Handling of Out-of-Order Frames | Retransmission Behavior |
| :--- | :--- | :--- | :--- |
| **One-Bit ARQ (Exp 5)** | 1 | Stop-and-wait (single frame at a time) | Retransmits only the single timed-out frame |
| **Go-Back-N (Exp 6)** | 4 | Discards out-of-order frames; sends cumulative ACK | Retransmits the entire active window from base |
| **Selective Repeat (Exp 7)** | 4 | Buffers out-of-order frames; sends individual ACKs | Retransmits only the specific timed-out frame |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_6_Go_Back_N** and run:

```bash
g++ receiver.cpp -o receiver.exe -lws2_32
g++ sender.cpp -o sender.exe -lws2_32
```

## 5. Execution Steps

**Important:** Start the receiver first, then start the sender. No user input is required; frames 0 through 7 are transmitted automatically.

**Terminal 1 – Receiver (Start First)**

```powershell
.\receiver.exe
```

The receiver displays **Go-Back-N Receiver Started** and waits on port 54006.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. The sender transmits the initial window of Frames 0, 1, 2, and 3.
2. The receiver delivers Frames 0 and 1, simulates loss of Frame 2, and discards out-of-order Frame 3 while sending cumulative ACK **A|1**.
3. When the 2-second timer expires, the sender begins Go-Back-N retransmission and resends all outstanding frames starting from Frame 2.
4. Both programs finish and exit automatically once all 8 frames (0 through 7) are acknowledged.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | udp port 54006 | Applied **before** starting capture |
| **Display Filter** | udp.port == 54006 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **udp port 54006** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2.
5. Wait until both programs terminate, then click **Stop capturing packets**.
6. Enter **udp.port == 54006** in the **Display Filter** bar and press **Enter**.
7. Inspect the UDP payloads:
   - Expand **User Datagram Protocol**, then **Data** on each packet.
   - Observe **D|0|Message_0** through **D|3|Message_3**, cumulative **A|0** and **A|1**, duplicate **A|1** when Frame 3 is discarded, and the Go-Back-N retransmission burst starting from **D|2|Message_2**.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Receiver (Excerpt)**

```text
Go-Back-N Receiver Started
Waiting for data frames...

Received Frame: D|0|Message_0
Frame accepted.
Delivered: Message_0
Sent cumulative ACK: 0

Received Frame: D|1|Message_1
Frame accepted.
Delivered: Message_1
Sent cumulative ACK: 1

Received Frame: D|2|Message_2
Simulating loss of frame 2.
Frame discarded. No ACK sent.

Received Frame: D|3|Message_3
Out-of-order or duplicate frame discarded.
Sent cumulative ACK: 1
...
All frames received successfully!
```

**Terminal 2 – Sender (Excerpt)**

```text
Go-Back-N Sender Started
Window Size: 4
Total Frames: 8
Sent Frame 0: D|0|Message_0
Sent Frame 1: D|1|Message_1
Sent Frame 2: D|2|Message_2
Sent Frame 3: D|3|Message_3
Received ACK: 0
Window moved forward.
New Base: 1
Sent Frame 4: D|4|Message_4
Received ACK: 1
Window moved forward.
New Base: 2
Sent Frame 5: D|5|Message_5
Received ACK: 1
Duplicate or outdated ACK ignored.

Timeout occurred!
Go-Back-N retransmission started.
Sent Frame 2: D|2|Message_2
Sent Frame 3: D|3|Message_3
Sent Frame 4: D|4|Message_4
Sent Frame 5: D|5|Message_5
...
All frames transmitted and acknowledged!
```

## 8. Troubleshooting

- **Sender loops repeatedly on timeout:** Confirm receiver.exe was started before sender.exe.
- **Bind failed.:** Port 54006 is already in use by another process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **udp port 54006** are selected.

## 9. Result

Successfully demonstrated Go-Back-N ARQ over UDP on port 54006 with window size 4, cumulative acknowledgements, and full-window retransmission after simulated loss of Frame 2.
