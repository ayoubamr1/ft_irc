// #include "server.hpp"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "stdio.h"

int main (int ac , char **av){

	// Server ser;
	
	// if (ac != 3){
	// 	std::cout << "Error in argument count\n";
	// 	exit(1);
	// }

	
	// int port = atoi(av[1]);
	// char *pass = av[2];

	// // std::cout << "port = : " << port << " password = : " << pass << std::endl;

	// ser.CreatServer(port, pass);

// 	struct sockaddr_in antelope;
// 	char *some_addr;

// 	inet_aton("127.0.0.1", &antelope.sin_addr); // store IP in antelope

// 	some_addr = inet_ntoa(antelope.sin_addr); // return the IP
// 	printf("%s\n", some_addr); // prints "127.0.0.1"

// // and this call is the same as the inet_aton() call, above:
// 	antelope.sin_addr.s_addr = inet_addr("127.0.0.1");

	unsigned short port = 8080;
    unsigned short network_port;

    network_port = htons(port);

    printf("Host order: %x\n", port);
    printf("Network order: %x\n", network_port);

}