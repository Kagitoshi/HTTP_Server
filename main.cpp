// Preventing the automatic inclusion of winsock.h which will cause issues
// for winsock2.h
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <iostream>
#include <winsock2.h> // Windows socket library
#include <ws2tcpip.h> // WinSock2 Extension for TCP/IP protocols
#include <cstdio>

#pragma comment(lib, "Ws2_32.lib") // Tells the linker that the Ws2_32.lib file is needed

int main(int argc, char *argv[])
{
    // Making a call to WSAStartup() to work with the sockets
    WSADATA wsaData;

    if (WSAStartup (MAKEWORD(2, 2), &wsaData) != 0)
    {
        fprintf(stderr, "WSAStartup failed.\n");
        exit(1);
    }

    if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2)
    {
        fprintf(stderr, "Version 2.2 of Winsock not available.\n");
        WSACleanup();
        exit(2);
    }



    struct addrinfo hints;
    struct addrinfo* res;
    struct addrinfo* p;

    int status;

    char ipstr[INET6_ADDRSTRLEN];

    if (argc != 2)
    {
        fprintf(stderr, "usage: showip hostname\n");
        return 1;
    }

    memset(&hints, 0, sizeof hints); // Make sure the struct is empty
    hints.ai_family = AF_UNSPEC;              // I don't care if it is IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;          // TCP Stream sockets

    if ((status = getaddrinfo(argv[1], NULL, &hints, &res)) != 0 )
    {
        fprintf(stderr,"getaddrinfo: %s\n", gai_strerror(status));
        WSACleanup();

        return 2;
    }

    printf("IP address for %s: \n\n", argv[1]);

    for ( p = res; p != NULL; p = p->ai_next)
    {
        void* addr;
        const char *ipver;
        struct sockaddr_in* ipv4;
        struct sockaddr_in6* ipv6;

        // Get the pointer to the address itself
        // different fields in IPv4 and IPv6
        if (p->ai_family == AF_INET) // IPv4
        {
            ipv4 = (struct sockaddr_in* ) p->ai_addr;
            addr = &(ipv4->sin_addr);
            ipver = "IPv4";
        }
        else // IPv6
        {
            ipv6 = (struct sockaddr_in6* )p->ai_addr;
            addr = &(ipv6->sin6_addr);
            ipver = "IPv6";
        }

        // convert the IP to a string and print it.
        inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
        printf(" %s: %s\n", ipver, ipstr);
    }

    // Terminate Winsock.
    WSACleanup();

    freeaddrinfo(res); // Free the linked-list

    return 0;
}