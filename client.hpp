#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>

class Client{

	private :

		int _fd;
		std::string _ipaddress;
		std::string _buffer;

		std::string _nickname;
		std::string _username;
		std::string _hostname;
		std::string _servername;
		std::string _realname;
		bool		isregistered;

	public :

		Client();
		Client(int fd);
		~Client();



};





#endif