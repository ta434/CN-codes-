#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <iomanip>

using namespace std;

// Convert network byte order (Big-Endian) to host byte order
uint16_t ntoh16(uint16_t v) { return (v << 8) | (v >> 8); }
uint32_t ntoh32(uint32_t v) {
    return ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) |
           ((v >> 8) & 0xFF00) | ((v >> 24) & 0xFF);
}

#pragma pack(push, 1) // Prevent compiler padding so structs match exact wire bytes

struct PcapGlobalHeader {
    uint32_t magic, snaplen, network;
    uint16_t v_major, v_minor;
    int32_t  thiszone;
    uint32_t sigfigs;
};

struct PcapPacketHeader {
    uint32_t ts_sec, ts_usec, incl_len, orig_len;
};

// 1. Ethernet Header (14 Bytes)
struct EthernetHeader {
    uint8_t  dst_mac[6];
    uint8_t  src_mac[6];
    uint16_t eth_type;
};

// 2. IPv4 Header (20 Bytes)
struct IPv4Header {
    uint8_t  ver_ihl;
    uint8_t  tos;
    uint16_t total_len;
    uint16_t id;
    uint16_t frag_off;
    uint8_t  ttl;
    uint8_t  protocol;
    uint16_t checksum;
    uint8_t  src_ip[4];
    uint8_t  dst_ip[4];
};

// 3. TCP Header (20 Bytes)
struct TCPHeader {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint8_t  offset_res;
    uint8_t  flags;
    uint16_t window;
    uint16_t checksum;
    uint16_t urg_ptr;
};

// 4. UDP Header (8 Bytes)
struct UDPHeader {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint16_t checksum;
};

#pragma pack(pop)

void printMac(const uint8_t mac[6]) {
    for (int i = 0; i < 6; i++)
        cout << hex << setw(2) << setfill('0') << (int)mac[i] << (i < 5 ? ":" : "");
    cout << dec;
}

void printIP(const uint8_t ip[4]) {
    cout << (int)ip[0] << "." << (int)ip[1] << "." << (int)ip[2] << "." << (int)ip[3];
}

int main() {
    ifstream file("capture.pcap", ios::binary);
    if (!file) {
        cout << "Error: Could not open capture.pcap\n";
        return 1;
    }

    // Skip 24-byte PCAP global header
    PcapGlobalHeader globalHdr;
    file.read(reinterpret_cast<char*>(&globalHdr), sizeof(globalHdr));

    PcapPacketHeader pktHdr;
    int pktCount = 0, ethCount = 0, ipCount = 0, tcpCount = 0, udpCount = 0;

    while (file.read(reinterpret_cast<char*>(&pktHdr), sizeof(pktHdr))) {
        vector<uint8_t> buf(pktHdr.incl_len);
        file.read(reinterpret_cast<char*>(buf.data()), pktHdr.incl_len);
        pktCount++;
        ethCount++;

        // --- 1. ETHERNET ---
        auto* eth = reinterpret_cast<EthernetHeader*>(buf.data());
        uint16_t ethType = ntoh16(eth->eth_type);

        if (pktCount <= 10) { // Display details for first 10 packets
            cout << "\n--- Packet #" << pktCount << " (" << pktHdr.orig_len << " bytes) ---\n";
            cout << "[Ethernet] Src MAC: "; printMac(eth->src_mac);
            cout << " -> Dst MAC: "; printMac(eth->dst_mac);
            cout << " | Type: 0x" << hex << ethType << dec << "\n";
        }

        // --- 2. IPv4 (EtherType 0x0800) ---
        if (ethType == 0x0800) {
            ipCount++;
            auto* ip = reinterpret_cast<IPv4Header*>(buf.data() + 14);
            int ipHdrLen = (ip->ver_ihl & 0x0F) * 4;

            if (pktCount <= 10) {
                cout << "[IPv4]     Src IP: "; printIP(ip->src_ip);
                cout << " -> Dst IP: "; printIP(ip->dst_ip);
                cout << " | TTL: " << (int)ip->ttl
                     << " | Protocol: " << (int)ip->protocol << "\n";
            }

            uint8_t* transportPtr = buf.data() + 14 + ipHdrLen;

            // --- 3. TCP (Protocol 6) ---
            if (ip->protocol == 6) {
                tcpCount++;
                auto* tcp = reinterpret_cast<TCPHeader*>(transportPtr);
                if (pktCount <= 10) {
                    cout << "[TCP]      Src Port: " << ntoh16(tcp->src_port)
                         << " -> Dst Port: " << ntoh16(tcp->dst_port)
                         << " | Seq: " << ntoh32(tcp->seq_num)
                         << " | Ack: " << ntoh32(tcp->ack_num)
                         << " | Win: " << ntoh16(tcp->window) << "\n";
                }
            }
            // --- 4. UDP (Protocol 17) ---
            else if (ip->protocol == 17) {
                udpCount++;
                auto* udp = reinterpret_cast<UDPHeader*>(transportPtr);
                if (pktCount <= 10) {
                    cout << "[UDP]      Src Port: " << ntoh16(udp->src_port)
                         << " -> Dst Port: " << ntoh16(udp->dst_port)
                         << " | Length: " << ntoh16(udp->length) << "\n";
                }
            }
        }
    }

    cout << "\n=== Packet Summary ===\n"
         << "Ethernet : " << ethCount << "\n"
         << "IPv4     : " << ipCount  << "\n"
         << "TCP      : " << tcpCount << "\n"
         << "UDP      : " << udpCount << "\n";

    return 0;
}