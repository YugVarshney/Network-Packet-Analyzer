#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ip_icmp.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int main() {
    int s = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (s < 0) {
        cout << "Socket creation failed\n";
        return 1;
    }

    unsigned char buffer[65536];
    ofstream log("packets.log");

    while (true) {
        int len = recvfrom(s, buffer, sizeof(buffer), 0, nullptr, nullptr);

        if (len <= 0) continue;

        struct iphdr *ip = (struct iphdr *)(buffer + 14);

        sockaddr_in src, dst;
        src.sin_addr.s_addr = ip->saddr;
        dst.sin_addr.s_addr = ip->daddr;

        log << "\n====================================\n";
        log << "Source IP: " << inet_ntoa(src.sin_addr) << "\n";
        log << "Destination IP: " << inet_ntoa(dst.sin_addr) << "\n";

        switch (ip->protocol) {
            case IPPROTO_TCP: {
                tcphdr *tcp = (tcphdr *)(buffer + 14 + ip->ihl * 4);

                log << "Protocol: TCP\n";
                log << "Source Port: " << ntohs(tcp->source) << "\n";
                log << "Destination Port: " << ntohs(tcp->dest) << "\n";
                break;
            }

            case IPPROTO_UDP: {
                udphdr *udp = (udphdr *)(buffer + 14 + ip->ihl * 4);

                log << "Protocol: UDP\n";
                log << "Source Port: " << ntohs(udp->source) << "\n";
                log << "Destination Port: " << ntohs(udp->dest) << "\n";
                break;
            }

            case IPPROTO_ICMP: {
                log << "Protocol: ICMP\n";
                break;
            }

            default:
                log << "Protocol: Other\n";
        }

        log.flush();
    }

    close(s);
    return 0;
}