// #ifndef CLIENT_HPP
// #define CLIENT_HPP

// #include <iostream>
// class Client
// {
// private:
//     int _fd;                // The socket ID
//     std::string _ipaddress; // To know who they are
//     std::string _buffer;    // The "Notepad" for partial commands

//     std::string _nickname;
//     std::string _username;
//     std::string _hostname;
//     std::string _servername;
//     std::string _realname;

//     bool _isregistered;

// public:
//     Client();
//     Client(const int fd);
//     ~Client();
//     void set_ipadd(const std::string);
//     void set_buffer(const std::string);
//     void set_nickname(const std::string);
//     void set_username(const std::string);
//     void set_hostname(const std::string);
//     void set_servername(const std::string);
//     void set_realname(const std::string);

//     std::string get_buffer() const;
//     std::string get_nickname() const;
//     std::string get_username() const;
//     std::string get_hostname() const;
//     std::string get_servername() const;
//     std::string get_realname() const;
//     bool get_isregistered() const;

//     void erase_buffer(size_t pos);
// };

// #endif

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>

class Client
{

private:
	int _fd;
	std::string _ipaddress;
	std::string _buffer;

	std::string _nickname;
	std::string _username;
	std::string _hostname;
	std::string _servername;
	std::string _realname;

	bool _isregistered;
	bool _passAccepted;
	bool _hasNick;
	bool _hasUser;

	int _authState;

public:
	Client();
	Client(int fd);
	~Client();
	void SetFd(int fd);
	void set_ipadd(const std::string);
	void set_buffer(const std::string);
	void set_nickname(const std::string);
	void set_username(const std::string);
	void set_hostname(const std::string);
	void set_servername(const std::string);
	void set_realname(const std::string);
	void set_isregistered();
	void set_passAccepted();
	void set_hasNick();
	void set_hasUser();

	void SetAuthState(int state);

	std::string &get_buffer();
	std::string get_nickname() const;
	std::string get_username() const;
	std::string get_hostname() const;
	std::string get_servername() const;
	std::string get_realname() const;
	bool get_isregistered() const;
	int getFd() const;
	bool get_passAccepted() const;
	bool get_hasNick() const;
	bool get_hasUser() const;
	std::string get_ipadd() const;

	void erase_buffer(size_t pos);

	int GetAuthState() const;
};

#endif