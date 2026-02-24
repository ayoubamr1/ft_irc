#include "server.hpp"


int main (int ac , char **av){

	Server ser;
	
	if (ac != 3){
		std::cout << "Error in argument count\n";
		exit(1);
	}

	
	int port = atoi(av[1]);
	char *pass = av[2];

	// std::cout << "port = : " << port << " password = : " << pass << std::endl;

	ser.CreatServer(port, pass);

}