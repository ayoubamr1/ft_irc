#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstdlib>

#define MY_SOCK_PATH "/home/ayameur/mysocket"
#define LISTEN_BACKLOG 50

int main() {
    int sfd, cfd;
    struct sockaddr_un my_addr, peer_addr;
    socklen_t peer_addr_size;

    // Remove any existing socket file
    unlink(MY_SOCK_PATH);

    sfd = socket(AF_UNIX, SOCK_STREAM, 0);
    std::cout << "Server socket fd = " << sfd << std::endl;
    if (sfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&my_addr, 0, sizeof(my_addr));
    my_addr.sun_family = AF_UNIX;
    strncpy(my_addr.sun_path, MY_SOCK_PATH, sizeof(my_addr.sun_path) - 1);

    if (bind(sfd, (struct sockaddr*)&my_addr, sizeof(my_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sfd, LISTEN_BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    std::cout << "Server is listening on " << MY_SOCK_PATH << std::endl;

    peer_addr_size = sizeof(peer_addr);
    cfd = accept(sfd, (struct sockaddr*)&peer_addr, &peer_addr_size);
    if (cfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    std::cout << "accept client fd = " << cfd << std::endl;
 
    std::cout << "Client connected!" << std::endl;

    // Example: read a message from client
    char buf[100];
    ssize_t numRead = read(cfd, buf, sizeof(buf) - 1);
    if (numRead > 0) {
        buf[numRead] = '\0';
        std::cout << "Received: " << buf << std::endl;
    }

    close(cfd);
    close(sfd);
    unlink(MY_SOCK_PATH);
    return 0;
}
