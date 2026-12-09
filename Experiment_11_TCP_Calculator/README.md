# Experiment 11: TCP Client-Server Calculator

## 1. Aim

To implement an interactive remote calculator over TCP where the client sends arithmetic and trigonometric operation requests to the server and receives computed results.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54004 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **server.cpp** | TCP server listening on port 54004. Parses newline-terminated requests for arithmetic (A\|op\|a\|b) supporting +, -, *, / (with division-by-zero check), trigonometric functions (T\|SIN/COS/TAN\|angle in degrees), and EXIT to close the session. |
| **client.cpp** | TCP client connecting to 127.0.0.1:54004. Displays an interactive menu for Arithmetic Calculator (1), Trigonometric Calculator (2), or Exit (0), sends formatted requests, and prints server responses. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_11_TCP_Calculator** and run:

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

The server displays **Calculator server waiting for client...** and listens on port 54004.

**Terminal 2 – Client (Start Second)**

```powershell
.\client.exe
```

1. Select an option from the menu:
   - **1 (Arithmetic Calculator):** Enter first number, operator (+, -, *, or /), and second number.
   - **2 (Trigonometric Calculator):** Choose 1 (Sine), 2 (Cosine), or 3 (Tangent), then enter the angle in degrees.
   - **0 (Exit):** Sends EXIT to the server and closes both programs cleanly.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54004 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54004 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54004** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **server.exe** in Terminal 1, then run **client.exe** in Terminal 2. Perform at least one arithmetic and one trigonometric calculation, then choose **0** to exit.
5. Click **Stop capturing packets**.
6. Enter **tcp.port == 54004** in the **Display Filter** bar and press **Enter**.
7. Inspect the **[PSH, ACK]** packets:
   - Expand **Transmission Control Protocol**, then **TCP payload** (or use **Follow**, then **TCP Stream**) to inspect plain-text requests such as A|+|10.000000|5.000000 and responses such as Result: 15.000000.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Server**

```text
Calculator server waiting for client...
Client connected!
Request received: A|+|10.000000|5.000000
Response sent: Result: 15.000000
Request received: T|SIN|30.000000
Response sent: Result: 0.500000
Client disconnected.
```

**Terminal 2 – Client**

```text
Connected to calculator server!

===== TCP CALCULATOR =====
1. Arithmetic Calculator
2. Trigonometric Calculator
0. Exit
Enter your choice: 1

--- Arithmetic Calculator ---
Enter first number: 10
Enter operator (+, -, *, /): +
Enter second number: 5

Server response: Result: 15.000000

===== TCP CALCULATOR =====
1. Arithmetic Calculator
2. Trigonometric Calculator
0. Exit
Enter your choice: 2

--- Trigonometric Calculator ---
1. Sine
2. Cosine
3. Tangent
Select operation: 1
Enter angle in degrees: 30

Server response: Result: 0.500000

===== TCP CALCULATOR =====
1. Arithmetic Calculator
2. Trigonometric Calculator
0. Exit
Enter your choice: 0
Calculator client closed.
```

## 8. Troubleshooting

- **Connection failed. Start the server first.:** Launch server.exe before client.exe.
- **Bind failed.:** Port 54004 is already occupied by another process.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **tcp port 54004** are selected.

## 9. Result

Successfully implemented a TCP client-server arithmetic and trigonometric calculator on port 54004 and verified request and response payloads in Wireshark.
