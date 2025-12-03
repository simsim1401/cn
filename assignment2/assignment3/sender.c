#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

#define BUF_SIZE 100

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <MyPort> <PeerPort>\n", argv[0]);
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int my_port = atoi(argv[1]);
    int peer_port = atoi(argv[2]);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in my_addr = {0}, peer_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(my_port);

    bind(sock, (struct sockaddr*)&my_addr, sizeof(my_addr));

    peer_addr.sin_family = AF_INET;
    peer_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    peer_addr.sin_port = htons(peer_port);

    char buffer[BUF_SIZE];
    int peer_len = sizeof(peer_addr);

    while (1) {
        // Send message
        printf("You: ");
        fgets(buffer, BUF_SIZE, stdin);
        sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr*)&peer_addr, peer_len);
        if (strncmp(buffer, "exit", 4) == 0) break;

        // Receive message
        recvfrom(sock, buffer, BUF_SIZE, 0, (struct sockaddr*)&peer_addr, &peer_len);
        buffer[strcspn(buffer, "\n")] = 0;
        printf("Peer: %s\n", buffer);
        if (strcmp(buffer, "exit") == 0) break;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
