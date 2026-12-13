#ifndef LWIP_HDR_LWIPOPTS_H
#define LWIP_HDR_LWIPOPTS_H

#define NO_SYS                          1
#define SYS_LIGHTWEIGHT_PROT            0
#define LWIP_NETCONN                    0
#define LWIP_SOCKET                     0

#define MEM_ALIGNMENT                   4
/* Every datagram coming out of the tunnel is copied into this heap, and
 * fragments wait here for reassembly. 32 KiB ran out during keyframe bursts. */
#define MEM_SIZE                        (256 * 1024)
#define MEMP_NUM_PBUF                   64
#define MEMP_NUM_UDP_PCB                8
#define MEMP_NUM_TCP_PCB                8
#define MEMP_NUM_TCP_PCB_LISTEN         4
#define MEMP_NUM_TCP_SEG                64
#define PBUF_POOL_SIZE                  32
#define PBUF_POOL_BUFSIZE               1600

#define LWIP_TCP                        1
#define TCP_MSS                         1460
#define TCP_SND_BUF                     (8 * TCP_MSS)
#define TCP_SND_QUEUELEN                (4 * TCP_SND_BUF / TCP_MSS)
#define TCP_WND                         (16 * TCP_MSS)

#define LWIP_UDP                        1

#define LWIP_IPV4                       1
#define IP_REASS_MAX_PBUFS              64
#define MEMP_NUM_REASSDATA              16
#define LWIP_IPV6                       0

#define LWIP_DHCP                       0
#define LWIP_DNS                        0
#define LWIP_ICMP                       1
#define LWIP_RAW                        0
#define LWIP_IGMP                       0
#define LWIP_ARP                        0
#define LWIP_ETHERNET                   0

#define CHECKSUM_GEN_IP                 1
#define CHECKSUM_GEN_UDP                1
#define CHECKSUM_GEN_TCP                1
/* WireGuard authenticates every inner packet, so checking the inner
 * checksums again only costs CPU. */
#define CHECKSUM_CHECK_IP               0
#define CHECKSUM_CHECK_UDP              0
#define CHECKSUM_CHECK_TCP              0

#define LWIP_STATS                      0
#define LWIP_DEBUG                      0

#endif
