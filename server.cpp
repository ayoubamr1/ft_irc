#include "server.hpp"

bool Server::_signals = false;

Server::Server() : _socketServ (-1) {}

Server::~Server() {}


void Server::CreatServer(int port, std::string pass){
	this->_port = port;
	this->_password = pass;
	servSocket();
	// Authentication();
	while (Server::_signals == false){
		
		int res = poll(&fds[0], fds.size(), -1); // pretection;
		// std::cout << "res = " << res << " ";
		for (size_t i = 0; i < fds.size(); i++){
			if (fds[i].revents && POLLIN){
				if (fds[i].fd == _socketServ)
					AccNewClient();
				else
					RecvNewData(fds[i].fd);
			}
		}
	}
	CloseFds();
}

void	Server::servSocket(){
	
	struct sockaddr_in addr;
	struct pollfd NewPoll;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(this->_port);
	addr.sin_addr.s_addr = INADDR_ANY;
	
	_socketServ = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServ == -1){
		std::cout << "Error in socket\n";
		std::exit(1);
		// close(fds);
	}
	bind(_socketServ, (struct sockaddr *) &addr, sizeof(addr)); // protection !!!
	listen(_socketServ, SOMAXCONN); // protection !!!


	NewPoll.fd = _socketServ;
	NewPoll.events = POLLIN;
	NewPoll.revents = 0;

	fds.push_back(NewPoll);
}

void	Server::AccNewClient(){
	Client Cli;
	struct pollfd NewPoll;
	struct sockaddr_in Cliaddr;
	socklen_t len = sizeof(Cliaddr);

	int clientFd = accept(_socketServ, (struct sockaddr*)&(Cliaddr),&len);
	if (clientFd == -1)
		std::cout << "accept failled\n"; return;
	fcntl(clientFd, F_SETFL, O_NONBLOCK); // protection

	NewPoll.fd = clientFd;
	NewPoll.events = POLLIN;
	NewPoll.revents = 0;

	Cli.SetFd(clientFd);
	// Cli.set_ipadd(inet_ntoa(Cliaddr.sin_addr)); // need  convert the ip address to string
	_clients.push_back(Cli); // prefered to use map instead of vector;
	fds.push_back(NewPoll);

	std::cout << "======Client " << clientFd << " Connected=======" << std::endl;
}

void	Server::RecvNewData(int fd){

	char buffer[1024];
	

	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes <= 0){
		
		std::cout << "Client " << fd << " Discconected" << std::endl;
		// ClearClients();
		close(fd);
	}
	else{

		buffer[bytes] = '\0';
		std::cout << "Client " << fd << " Data " << buffer << std::endl;
	}
	
}