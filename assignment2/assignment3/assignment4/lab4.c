#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

void run_server(int port) {
    WSADATA wsa;
    SOCKET server_sock, client_sock;
    struct sockaddr_in server, client;
    int c, recv_size;
    char buffer[1024];

    WSAStartup(MAKEWORD(2,2), &wsa);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if (bind(server_sock, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(server_sock);
        WSACleanup();
        exit(1);
    }

    listen(server_sock, 3);
    printf("Server listening on port %d...\n", port);

    c = sizeof(struct sockaddr_in);
    client_sock = accept(server_sock, (struct sockaddr*)&client, &c);
    if (client_sock == INVALID_SOCKET) {
        printf("Accept failed\n");
        closesocket(server_sock);
        WSACleanup();
        exit(1);
    }

    printf("Connected to client: IP = %s, Port = %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    while ((recv_size = recv(client_sock, buffer, sizeof(buffer), 0)) > 0) {
        buffer[recv_size] = '\0';
        printf("Client: %s\n", buffer);

        if (strcmp(buffer, "close") == 0)
            break;

        printf("Server: ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        send(client_sock, buffer, strlen(buffer), 0);
    }

    closesocket(client_sock);
    closesocket(server_sock);
    WSACleanup();
}

void run_client(char *ip, int port) {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in server;
    char buffer[1024];

    WSAStartup(MAKEWORD(2,2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip);
    server.sin_port = htons(port);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Connection failed\n");
        closesocket(sock);
        WSACleanup();
        exit(1);
    }

    printf("Connected to server.\n");

    while (1) {
        printf("Client: ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        send(sock, buffer, strlen(buffer), 0);

        if (strcmp(buffer, "close") == 0)
            break;

        int recv_size = recv(sock, buffer, sizeof(buffer), 0);
        buffer[recv_size] = '\0';
        printf("Server: %s\n", buffer);
    }

    closesocket(sock);
    WSACleanup();
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage:\n");
        printf("  Server mode: %s server <Port>\n", argv[0]);
        printf("  Client mode: %s client <IP> <Port>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "server") == 0 && argc == 3) {
        run_server(atoi(argv[2]));
    } 
    else if (strcmp(argv[1], "client") == 0 && argc == 4) {
        run_client(argv[2], atoi(argv[3]));
    } 
    else {
        printf("Invalid arguments.\n");
    }

    return 0;
}
