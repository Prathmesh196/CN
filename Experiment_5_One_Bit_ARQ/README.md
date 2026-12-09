# Experiment 5: One-Bit Sliding Window (Stop-and-Wait ARQ) over UDP

## 1. Aim

To implement the One-Bit Sliding Window (Stop-and-Wait ARQ) protocol over UDP using alternating 1-bit sequence numbers (0 and 1), acknowledgement timeouts, and automatic retransmission on simulated frame loss.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | UDP (AF_INET, SOCK_DGRAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54005 |
| **Protocol Parameters** | Window Size 1, Timeout 2000 ms, Max Retries 5 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | UDP receiver bound to port 54005. Expects alternating sequence numbers 0 and 1. Intentionally discards the very first data frame (DROP_FIRST_DATA = true) to trigger sender timeout and retransmission, then accepts frames and sends A followed by the sequence number. |
| **sender.cpp** | UDP sender targeting 127.0.0.1:54005 with a 2-second receive timeout and up to 5 retries. Sends frames formatted as **D\|sequence\|payload** and waits for **A\|sequence**. |
| **Experiment_5_One_Bit_ARQ_Capture.pcapng** | Sample Wireshark capture file stored in the folder. |

### Protocol Comparison (Experiments 5, 6, and 7)

| Protocol | Window Size | Receiver Handling of Out-of-Order Frames | Retransmission Behavior |
| :--- | :--- | :--- | :--- |
| **One-Bit ARQ (Exp 5)** | 1 | Not applicable (stop-and-wait, alternating 0/1) | Retransmits the single unacknowledged frame after timeout |
| **Go-Back-N (Exp 6)** | 4 | Discards out-of-order frames; sends cumulative ACK | Retransmits all outstanding frames from base on timeout |
| **Selective Repeat (Exp 7)** | 4 | Buffers out-of-order frames; sends individual ACKs | Retransmits only the specific frame that timed out |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_5_One_Bit_ARQ** and run:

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

The receiver displays **One-Bit ARQ Receiver Started** and **Waiting for data frames...**.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. At **Enter message:**, type a message (for example, Hello) and press **Enter**.
2. On the **first** frame, the receiver simulates frame loss by discarding it without sending an ACK.
3. After 2 seconds, the sender prints **ACK Timeout! Retransmitting frame...** and resends D|0|Hello. The receiver accepts the retransmission and replies with **A|0**.
4. Continue sending messages; sequence numbers alternate between 0 and 1.
5. Type **exit** and press **Enter** in Terminal 2 to send the termination frame and exit both programs cleanly.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | udp port 54005 | Applied **before** starting capture |
| **Display Filter** | udp.port == 54005 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **udp port 54005** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2, send a message, and type **exit**.
5. Click **Stop capturing packets**.
6. Enter **udp.port == 54005** in the **Display Filter** bar and press **Enter**.
7. Inspect the UDP datagrams:
   - Expand **User Datagram Protocol**, then **Data** to inspect the frame payload.
   - Observe the initial **D|0|Hello** packet with no ACK reply, followed approximately 2 seconds later by the retransmitted **D|0|Hello** and the **A|0** acknowledgement.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Receiver**

```text
One-Bit ARQ Receiver Started
Waiting for data frames...

Frame received: D|0|Hello
Simulating frame loss!
Frame discarded. No ACK sent.

Frame received: D|0|Hello
New frame accepted.
Delivered message: Hello
Sent A|0

Frame received: D|1|__EXIT__
New frame accepted.
Termination request received.
Sent A|1
Receiver terminated.
```

**Terminal 2 – Sender**

```text
One-Bit ARQ Sender Started
Enter messages to send (type exit to stop).

Enter message: Hello

Sending Frame: D|0|Hello
Sequence Number: 0
Attempt: 1
ACK Timeout! Retransmitting frame...

Sending Frame: D|0|Hello
Sequence Number: 0
Attempt: 2
ACK 0 received successfully!

Enter message: exit

Sending Frame: D|1|__EXIT__
Sequence Number: 1
Attempt: 1
ACK 1 received successfully!
Communication terminated.
```

## 8. Troubleshooting

- **Maximum retries reached. Stopping sender.:** receiver.exe was not running when sender.exe transmitted. Start receiver.exe first.
- **Bind failed.:** Port 54005 is already in use by another process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** is selected and the capture filter is **udp port 54005**.

## 9. Result

Successfully implemented One-Bit Stop-and-Wait ARQ over UDP on port 54005, demonstrating alternating 0/1 sequence numbers, 2-second ACK timeout, automatic retransmission on simulated packet loss, and Wireshark packet verification.
