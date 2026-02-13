#include "server.hpp"

bool Server::_signals = false;

Server::Server() : _socketServ (-1) {}

Server::~Server() {}


void Server::servInit(){
	this->_port = 5555;
	servSocket();
	while (true){

		servSocket();

	}
}

void::Server::servSocket(){

	_socketServ = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServ == -1){
		std::cout << "Error in socket\n";
		std::exit(1);
		// close(fds);
	}
	sockaddr add;
	add.sa_family = AF_INET;
}