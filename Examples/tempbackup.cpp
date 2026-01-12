#include <iostream>
#include <winsock2.h> // Windows socket library
#include <ws2tcpip.h> // WinSock2 Extension for TCP/IP protocols
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib") // Tells the linker that the Ws2_32.lib file is needed




int main()
{

    // // The below code is for a server that wnats to listen on port 3490
    // int status;
    // struct addrinfo hints;
    // struct addrinfo *servinfo; // Will point to the results
    //
    // memset(&hints, 0, sizeof hints); // Make sure the struct is empty
    // hints.ai_family = AF_UNSPEC;              // I don't care if it is IPv4 or IPv6
    // hints.ai_socktype = SOCK_STREAM;          // TCP Stream sockets
    // hints.ai_flags = AI_PASSIVE;              // Fill in my IP for me, please...
    // // The 'AI_PASSIVE' flag tells getaddrinfo() to assign the address of my
    // // local host to the socket structures. No need to hardcode it.
    // // If I wanted to specify it, the 'NULL' argument in the parameter below
    // // can be replaced with a hardcoded IP.
    //
    // if ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0 )
    // {
    //     fprintf(stderr,"gai error: %s\n", gai_strerror(status));
    //     exit(1);
    // }
    //
    // freeaddrinfo(servinfo); // Free the linked-list

    // // The below code is for a client that wants to connect to a particular server
    // // In this example the server being "www.example.net" port 3490
    // int status;
    // struct addrinfo hints;
    // struct addrinfo *servinfo;
    //
    // memset(&hints, 0, sizeof hints); // Make sure the struct is empty
    // hints.ai_family = AF_UNSPEC;              // I don't care if it is IPv4 or IPv6
    // hints.ai_socktype = SOCK_STREAM;          // TCP Stream sockets
    //
    // // Get ready to connect
    // status = getaddrinfo("www.example.net", "3490", &hints, &servinfo);
    //
    // // servinfo now points to a linked list of 1 or more
    // // struct addrinfos

    std::cout << "Hello, World.\n";

    return 0;
}