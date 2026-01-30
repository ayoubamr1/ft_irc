// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <sys/socket.h>
// #include <sys/un.h>
// #include <unistd.h>

// #define MY_SOCK_PATH "/home/ayameur/mysocket"

// int main(void) {
//     int sockfd;
//     struct sockaddr_un addr;

//     sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
//     if (sockfd == -1) {
//         perror("socket");
//         exit(EXIT_FAILURE);
//     }

//     memset(&addr, 0, sizeof(struct sockaddr_un));
//     addr.sun_family = AF_UNIX;
//     strncpy(addr.sun_path, MY_SOCK_PATH, sizeof(addr.sun_path) - 1);

//     if (connect(sockfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1) {
//         perror("connect");
//         exit(EXIT_FAILURE);
//     }

//     printf("=======Connected to server!==========\n");
//     close(sockfd);
//     return 0;
// }

#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstdlib>

#define MY_SOCK_PATH "/home/ayameur/mysocket"

int main() {
	int sockfd;
	struct sockaddr_un addr;

	sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sockfd == -1) {
		perror("socket");
		exit(EXIT_FAILURE);
	}

	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, MY_SOCK_PATH, sizeof(addr.sun_path) - 1);

	if (connect(sockfd, (struct sockaddr*)&addr, sizeof(struct sockaddr_un)) == -1) {
		perror("connect");
		exit(EXIT_FAILURE);
	}

	std::cout << "Connected to server!" << std::endl;

	// Example: send a message to server
	const char* msg = "Hello from client!";
	write(sockfd, msg, strlen(msg));

	close(sockfd);
	return 0;
}