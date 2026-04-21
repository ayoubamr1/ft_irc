// #include "client.hpp"

// Client::Client() {}

// Client::Client(const int fd) : _fd(fd), _ipaddress(""), _buffer(""), _nickname(""), _username(""), _isregistered(false) {}

// Client::~Client() {}

// void Client::set_buffer(const std::string buffer)
// {
//     this->_buffer = buffer;
// }

// void Client::set_ipadd(const std::string ip_address)
// {
//     this->_ipaddress = ip_address;
// }

// void Client::set_nickname(const std::string nickname)
// {
//     this->_nickname = nickname;
// }

// void Client::set_username(const std::string username)
// {
//     this->_username = username;
// }

// void Client::set_hostname(const std::string hostname)
// {
//     this->_hostname = hostname;
// }

// void Client::set_servername(const std::string servername)
// {
//     this->_servername = servername;
// }

// void Client::set_realname(const std::string realname)
// {
//     this->_realname = realname;
// }

// std::string Client::get_buffer() const
// {
//     return _buffer;
// }

// std::string Client::get_nickname() const
// {
//     return _nickname;
// }

// std::string Client::get_username() const
// {
//     return _username;
// }

// std::string Client::get_hostname() const
// {
//     return _hostname;
// }

// std::string Client::get_servername() const
// {
//     return _servername;
// }

// std::string Client::get_realname() const
// {
//     return _realname;
// }

// bool Client::get_isregistered() const
// {
//     return _isregistered;
// }

// void Client::erase_buffer(size_t pos)
// {
//     this->_buffer.erase(0, pos);
// }

#include "client.hpp"

Client::Client() : _fd(-1), _ipaddress(""), _buffer(""), _nickname(""), _username(""),
				   _hostname(""), _servername(""), _realname(""),
				   _isregistered(false), _passAccepted(false), _hasNick(false), _hasUser(false),
				   _authState(0) {}

// Client::Client(int fd) : _fd (fd), _ipaddress(""), _buffer(""), _nickname(""), _username(""),
// _isregistered(false), _passAccepted(false), _hasNick(false), _hasUser(false){}

Client::Client(int fd) : _fd(fd), _ipaddress(""), _buffer(""), _nickname(""), _username(""),
						 _isregistered(false), _passAccepted(false), _hasNick(false), _hasUser(false), _authState(0) {}

Client::~Client() {}

void Client::SetFd(int fd)
{
	this->_fd = fd;
}

void Client::set_buffer(const std::string buffer)
{
	this->_buffer = buffer;
}

void Client::set_ipadd(const std::string ipaddress)
{
	this->_ipaddress = ipaddress;
}

void Client::set_nickname(const std::string nickname)
{
	this->_nickname = nickname;
}

void Client::set_username(const std::string username)
{
	this->_username = username;
}

void Client::set_hostname(const std::string hostname)
{
	this->_hostname = hostname;
}

void Client::set_servername(const std::string servername)
{
	this->_servername = servername;
}

void Client::set_realname(const std::string realname)
{
	this->_realname = realname;
}

void Client::set_isregistered()
{
	this->_isregistered = true;
}

void Client::set_passAccepted()
{
	this->_passAccepted = true;
}

void Client::set_hasNick()
{
	this->_hasNick = true;
}

void Client::set_hasUser()
{
	this->_hasUser = true;
}

int Client::getFd() const
{
	return (_fd);
}

std::string &Client::get_buffer()
{
	return (_buffer);
}

std::string Client::get_nickname() const
{
	return (_nickname);
}

std::string Client::get_username() const
{
	return (_username);
}

std::string Client::get_hostname() const
{
	return (_hostname);
}

std::string Client::get_servername() const
{
	return (_servername);
}

std::string Client::get_realname() const
{
	return (_realname);
}

bool Client::get_isregistered() const
{
	return (_isregistered);
}

void Client::erase_buffer(size_t pos)
{
	this->_buffer.erase(0, pos);
}

void Client::SetAuthState(int state)
{
	this->_authState = state;
}

int Client::GetAuthState() const
{
	return (this->_authState);
}

bool Client::get_passAccepted() const
{
	return (this->_passAccepted);
}

bool Client::get_hasNick() const
{
	return (this->_hasNick);
}

bool Client::get_hasUser() const
{
	return (this->_hasUser);
}

std::string Client::get_ipadd() const
{
	return (this->_ipaddress);
}
