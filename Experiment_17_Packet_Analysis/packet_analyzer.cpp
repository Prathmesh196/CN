
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstdint>

using namespace std;

// Read a 16-bit value in network byte order
uint16_t readBE16(const unsigned char* data)
{
    return (uint16_t(data[0]) << 8) | data[1];
}

// Read a 32-bit value according to PCAP file byte order
uint32_t read32(const unsigned char* data, bool littleEndian)
{
    if (littleEndian)
    {
        return uint32_t(data[0]) |
               (uint32_t(data[1]) << 8) |
               (uint32_t(data[2]) << 16) |
               (uint32_t(data[3]) << 24);
    }

    return (uint32_t(data[0]) << 24) |
           (uint32_t(data[1]) << 16) |
           (uint32_t(data[2]) << 8) |
           uint32_t(data[3]);
}

// Convert MAC address into readable format
string getMAC(const unsigned char* data)
{
    stringstream ss;

    for (int i = 0; i < 6; i++)
    {
        if (i != 0)
            ss << ":";

        ss << hex << setw(2) << setfill('0')
           << (int)data[i];
    }

    return ss.str();
}

// Convert IPv4 address into readable format
string getIP(const unsigned char* data)
{
    stringstream ss;

    ss << (int)data[0] << "."
       << (int)data[1] << "."
       << (int)data[2] << "."
       << (int)data[3];

    return ss.str();
}

// Analyze an individual captured packet
void analyzePacket(const vector<unsigned char>& packet,
                   int packetNumber)
{
    if (packet.size() < 14)
    {
        cout << "Packet too small for Ethernet header.\n";
        return;
    }

    const unsigned char* data = packet.data();

    cout << "\n====================================\n";
    cout << "PACKET NUMBER: " << packetNumber << "\n";
    cout << "====================================\n";

    // 1. Ethernet Header
    cout << "\n--- ETHERNET HEADER ---\n";

    cout << "Destination MAC: " << getMAC(data) << "\n";
    cout << "Source MAC     : " << getMAC(data + 6) << "\n";

    uint16_t etherType = readBE16(data + 12);

    cout << "EtherType      : 0x"
         << hex << etherType << dec << "\n";

    cout << "Ethernet Header Length: 14 bytes\n";

    // Check for IPv4
    if (etherType != 0x0800)
    {
        cout << "\nNot an IPv4 packet. "
             << "Further IP analysis skipped.\n";
        return;
    }

    // 2. IPv4 Header
    if (packet.size() < 34)
    {
        cout << "Incomplete IPv4 header.\n";
        return;
    }

    const unsigned char* ip = data + 14;

    int version = ip[0] >> 4;
    int ipHeaderLength = (ip[0] & 0x0F) * 4;

    if (version != 4 || ipHeaderLength < 20 ||
        packet.size() < 14 + (size_t)ipHeaderLength)
    {
        cout << "Invalid or incomplete IPv4 header.\n";
        return;
    }

    uint16_t totalLength = readBE16(ip + 2);
    uint16_t identification = readBE16(ip + 4);
    uint16_t fragmentField = readBE16(ip + 6);

    int ttl = ip[8];
    int protocol = ip[9];

    cout << "\n--- IP HEADER ---\n";

    cout << "Version          : " << version << "\n";
    cout << "Header Length    : " << ipHeaderLength << " bytes\n";
    cout << "Total Length     : " << totalLength << " bytes\n";
    cout << "Identification   : " << identification << "\n";
    cout << "TTL              : " << ttl << "\n";
    cout << "Protocol Number  : " << protocol << "\n";
    cout << "Source IP        : " << getIP(ip + 12) << "\n";
    cout << "Destination IP   : " << getIP(ip + 16) << "\n";

    int fragmentOffset = fragmentField & 0x1FFF;

    if (fragmentOffset != 0)
    {
        cout << "Non-initial IP fragment; "
             << "transport header not analyzed.\n";
        return;
    }

    size_t transportOffset = 14 + ipHeaderLength;

    if (packet.size() < transportOffset + 4)
    {
        cout << "Transport header is incomplete.\n";
        return;
    }

    const unsigned char* transport =
        data + transportOffset;

    // 3. TCP Header
    if (protocol == 6)
    {
        if (packet.size() < transportOffset + 20)
        {
            cout << "Incomplete TCP header.\n";
            return;
        }

        int tcpHeaderLength = (transport[12] >> 4) * 4;

        if (tcpHeaderLength < 20 ||
            packet.size() < transportOffset +
                            (size_t)tcpHeaderLength)
        {
            cout << "Invalid or incomplete TCP header.\n";
            return;
        }

        cout << "\n--- TCP HEADER ---\n";

        cout << "Source Port      : "
             << readBE16(transport) << "\n";

        cout << "Destination Port : "
             << readBE16(transport + 2) << "\n";

        cout << "Sequence Number  : "
             << read32(transport + 4, false) << "\n";

        cout << "Acknowledgment   : "
             << read32(transport + 8, false) << "\n";

        cout << "Header Length    : "
             << tcpHeaderLength << " bytes\n";

        unsigned char flags = transport[13];

        cout << "Flags            : ";

        if (flags & 0x02) cout << "SYN ";
        if (flags & 0x10) cout << "ACK ";
        if (flags & 0x01) cout << "FIN ";
        if (flags & 0x04) cout << "RST ";
        if (flags & 0x08) cout << "PSH ";
        if (flags & 0x20) cout << "URG ";

        cout << "\n";

        cout << "Window Size      : "
             << readBE16(transport + 14) << "\n";
    }

    // 4. UDP Header
    else if (protocol == 17)
    {
        if (packet.size() < transportOffset + 8)
        {
            cout << "Incomplete UDP header.\n";
            return;
        }

        cout << "\n--- UDP HEADER ---\n";

        cout << "Source Port      : "
             << readBE16(transport) << "\n";

        cout << "Destination Port : "
             << readBE16(transport + 2) << "\n";

        cout << "UDP Length       : "
             << readBE16(transport + 4) << " bytes\n";

        cout << "Checksum         : 0x"
             << hex << readBE16(transport + 6)
             << dec << "\n";
    }
    else
    {
        cout << "\nOther IP protocol. "
             << "TCP/UDP analysis skipped.\n";
    }
}

int main()
{
    string filename;

    cout << "===== PACKET FORMAT ANALYZER =====\n";
    cout << "Enter PCAP file name: ";
    getline(cin, filename);

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "Unable to open PCAP file.\n";
        return 1;
    }

    // Read PCAP global header
    unsigned char globalHeader[24];

    file.read((char*)globalHeader, 24);

    if (file.gcount() != 24)
    {
        cout << "Invalid PCAP file.\n";
        return 1;
    }

    bool littleEndian;

    // Identify common classic PCAP byte orders
    if (globalHeader[0] == 0xD4 &&
        globalHeader[1] == 0xC3 &&
        globalHeader[2] == 0xB2 &&
        globalHeader[3] == 0xA1)
    {
        littleEndian = true;
    }
    else if (globalHeader[0] == 0xA1 &&
             globalHeader[1] == 0xB2 &&
             globalHeader[2] == 0xC3 &&
             globalHeader[3] == 0xD4)
    {
        littleEndian = false;
    }
    else
    {
        cout << "Unsupported PCAP format. "
             << "Save the capture as classic PCAP.\n";
        return 1;
    }

    uint32_t linkType = read32(globalHeader + 20,
                               littleEndian);

    if (linkType != 1)
    {
        cout << "This program requires Ethernet captures.\n";
        return 1;
    }

    cout << "\nPCAP file opened successfully!\n";
    cout << "Analyzing Ethernet packets...\n";

    int packetNumber = 0;

    while (true)
    {
        unsigned char packetHeader[16];

        file.read((char*)packetHeader, 16);

        if (file.gcount() == 0)
            break;

        if (file.gcount() != 16)
        {
            cout << "Incomplete packet record.\n";
            break;
        }

        uint32_t capturedLength =
            read32(packetHeader + 8, littleEndian);

        if (capturedLength > 10000000)
        {
            cout << "Invalid packet length.\n";
            break;
        }

        vector<unsigned char> packet(capturedLength);

        file.read((char*)packet.data(), capturedLength);

        if ((uint32_t)file.gcount() != capturedLength)
        {
            cout << "Incomplete packet data.\n";
            break;
        }

        packetNumber++;

        analyzePacket(packet, packetNumber);
    }

    cout << "\n====================================\n";
    cout << "Total Packets Analyzed: "
         << packetNumber << "\n";
    cout << "Packet analysis completed.\n";

    file.close();

    return 0;
}
