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
	// CloseFds();
}

void	Server::servSocket(){
	
	std::cout << "==============================\n";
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
	
	// while(true){

		Client Cli;
		struct pollfd NewPoll;
		struct sockaddr_in Cliaddr;
		socklen_t len = sizeof(Cliaddr);

		int clientFd = accept(_socketServ, (struct sockaddr*)&(Cliaddr),&len);
		if (clientFd == -1){
			std::cout << "accept failled\n"; 
			return;
		}
		fcntl(clientFd, F_SETFL, O_NONBLOCK); // protection
		
		NewPoll.fd = clientFd;
		NewPoll.events = POLLIN;
		NewPoll.revents = 0;
		
		Cli.SetFd(clientFd);
		// Cli.set_ipadd(inet_ntoa(Cliaddr.sin_addr)); // need  convert the ip address to string
		// _clients.push_back(Cli); // prefered to use map instead of vector;
		_clients[clientFd] = Cli;
		fds.push_back(NewPoll);
		
		std::cout << "======Client " << clientFd << " Connected=======" << std::endl;
	// }
}

void	Server::RecvNewData(int fd){

	std::map<int, Client>::iterator it = _clients.find(fd);
	if (it == _clients.end())
		return;
	Client &c = it->second;
	
	char buffer[1024];
	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes == 0){
		
		std::cout << "Client " << fd << " Discconected" << std::endl;
		// ClearClients();
		close(fd);
		return;
	}
	if (bytes < 0){
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return ;
		// ClearClients();
		close(fd);
		return;
	}
	// c.get_buffer().append(buffer, bytes);
	c.set_buffer(buffer);
	std::cout << "Buffer : "<< c.get_buffer() << std::endl;
	HundelClientBuffer(fd);
	
}

void	Server::HundelClientBuffer(int fd){
	
	std::map<int, Client>::iterator it = _clients.find(fd);
	if (it == _clients.end())
		return ;
	
	Client &c = it->second;
	size_t pos;
	
	while ((pos = c.get_buffer().find("\r\n")) != std::string::npos){
		std::string line = c.get_buffer().substr(0, pos);
		c.get_buffer().erase(0, pos + 2);
		processLine(line, fd);
	}
}

void	Server::processLine(std::string &line, int fd){

	std::map<int, Client>::iterator it = _clients.find(fd);
	if (it == _clients.end())
		return ;
	Client &c = it->second;
	if (!c.get_isregistered())
		ProcessAuth(fd, line);
	// else{
	// 	// processCommande(fd, line);
	// }
}
