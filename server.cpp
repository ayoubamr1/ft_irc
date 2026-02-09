#include "server.hpp"

bool Server::_signals = false;

Server::Server() : _socketServ (-1) {}

Server::~Server() {}


void Server::servInit(){
	this->_socketServ = 5555;
	servSocket();
}

