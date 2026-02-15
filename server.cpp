#include "server.hpp"

bool Server::_signals = false;

Server::Server() : _socketServ (-1) {}

Server::~Server() {}


void Server::servInit(){
	this->_port = 5555;
	servSocket();
	while (Server::_signals == false){
		
		

	}
}

void::Server::servSocket(){
	
	struct sockaddr_in add;
	add.sin_family = AF_INET;
	add.sin_port = htons(this->_port);
	add.sin_addr.s_addr = INADDR_ANY;
	
	_socketServ = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServ == -1){
		std::cout << "Error in socket\n";
		std::exit(1);
		// close(fds);
	}
	
}