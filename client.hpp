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
		bool		_isregistered;

		int			_authState;

	public :

		Client();
		Client(int fd);
		~Client();
		void	SetFd(int fd);
		void	set_ipadd(const std::string);
		void	set_buffer(const std::string);
		void	set_nickname(const std::string);
		void	set_username(const std::string);
		void	set_hostname(const std::string);
		void	set_servername(const std::string);
		void	set_realname(const std::string);
		void	set_isregistered(bool registered);

		std::string	get_buffer()  const;
		std::string get_nickname() const;
		std::string	get_username() const;
		std::string get_hostname() const;
		std::string get_servername() const;
		std::string get_realname() const;
		bool 		get_isregistered() const;
		int			getFd() const;

		void	erase_buffer(size_t pos);

		void	SetAuthState(int state);
        int		GetAuthState() const;


};





#endif