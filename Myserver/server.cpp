#include "server.hpp"

bool Server::_signals = false;

Server::Server() : _socketServ(-1) , _name("irc42"){}

Server::~Server() {}

void Server::send_response(int fd, const std::string &message)
{
	std::string final_msg = message;
	send(fd, final_msg.c_str(), final_msg.length(), 0);
}

void Server::broadcastToChannel(const std::string &chan, const std::string &msg) 
{
	Channel &c = _channels[chan];
	for (std::map<int, std::string>::const_iterator it = c.getClients().begin(); 
		 it != c.getClients().end(); ++it)
	{
		ssize_t ret = send(it->first, msg.c_str(), msg.length(), 0); ///
		if (ret == -1)
			return;
	}	
}

void Server::CreatServer(int port, std::string pass)
{
	this->_port = port;
	this->_password = pass;
	servSocket();

	while (Server::_signals == false)
	{

		if ((poll(&_fds[0], _fds.size(), -1) == -1) && Server::_signals == false)
			throw std::runtime_error("Error in Poll");
		for (size_t i = 0; i < _fds.size(); i++)
		{
			if (_fds[i].revents & POLLIN)
			{
				if (_fds[i].fd == _socketServ)
					AccNewClient();
				else
					RecvNewData(_fds[i].fd);
			}
		}
	}
	CloseFds();
}

void Server::servSocket()
{

	std::cout << "==============================\n";
	struct sockaddr_in addr;
	struct pollfd NewPoll;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(this->_port);
	addr.sin_addr.s_addr = INADDR_ANY;

	_socketServ = socket(AF_INET, SOCK_STREAM, 0);
	if (_socketServ == -1){
		throw std::runtime_error("Error in socket");
	}

	if (fcntl(_socketServ, F_SETFL, O_NONBLOCK) == -1){
		throw std::runtime_error("Error in fcntl 'server'");
	}

	int opt = 1;
	if (setsockopt(_socketServ, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0){
		throw std::runtime_error("Error in setsockopt");
	}

	if (bind(_socketServ, (struct sockaddr *) &addr, sizeof(addr)) < 0){
		throw std::runtime_error("Error in binding");
	}
	if (listen(_socketServ, SOMAXCONN) < 0){
		throw std::runtime_error("Error in listing");
	}
	

	NewPoll.fd = _socketServ;
	NewPoll.events = POLLIN;
	NewPoll.revents = 0;

	_fds.push_back(NewPoll);
}

void	Server::AccNewClient(){
	
		Client Cli;
		struct pollfd NewPoll;
		struct sockaddr_in Cliaddr;
		socklen_t len = sizeof(Cliaddr);

		int clientFd = accept(_socketServ, (struct sockaddr*)&(Cliaddr),&len);
		if (clientFd == -1){
			throw std::runtime_error("Error in accept");
		}
		if (fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1){
			throw std::runtime_error("Error in fcntl");
		}
		
		NewPoll.fd = clientFd;
		NewPoll.events = POLLIN;
		NewPoll.revents = 0;
		
		Cli.SetFd(clientFd);
		Cli.set_ipadd(inet_ntoa(Cliaddr.sin_addr));
		std::cout << "Client Family address : " << (Cliaddr.sin_family == AF_INET ? "IPV4 family" : "other") << std::endl;
		std::cout << "Client Port : " <<  ntohs(Cliaddr.sin_port) << std::endl;
		std::cout << "Server Port : " <<  this->_port << std::endl;
		std::cout << "Client when he is connected : " << inet_ntoa(Cliaddr.sin_addr) << std::endl;
		_clients[clientFd] = Cli;
		_fds.push_back(NewPoll);
		
		std::cout << "======Client " << clientFd << " Connected=======" << std::endl;
}

void Server::RecvNewData(int fd)
{

	std::map<int, Client>::iterator it = _clients.find(fd);
	if (it == _clients.end())
		return;
	Client &c = it->second;

	char buffer[1024];
	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes <= 0)
	{
		std::cout << "Client " << fd << " Discconected" << std::endl;
		RemoveClient(fd);
		close(fd);
		return;
	}
	buffer[bytes] = '\0';
	std::string msg = buffer;
	if (msg.length() > 510){
		send_response(fd, ERR_INPUTTOOLONG(c.get_servername(), c.get_nickname()));
		return;
	}
	std::string tmp = c.get_buffer();
	tmp.append(buffer, bytes);
	c.set_buffer(tmp);
	std::cout << "Received from " << fd << ": " << buffer << std::endl;
	std::cout << "client buffer " << fd << ": " << c.get_buffer() << std::endl;
	parsing(fd);
}

void Server::processLine(std::string &line, int fd)
{

	std::cout << "process line : " << line << std::endl;
	std::map<int, Client>::iterator it = _clients.find(fd);
	if (it == _clients.end())
		return;
	Client &c = it->second;
	if (!c.get_isregistered())
		ProcessAuth(fd, line);
	else
	{
		std::cout << "Client " << fd << " Command: " << line << std::endl;
	}
}
