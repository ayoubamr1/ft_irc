#include "server.hpp"


void Server::ProcessAuth(int fd, std::string data)
{
    std::cout << ">>> ProcessAuth called with: " << data << std::endl;

    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "Checking auth: pass=" << c.get_passAccepted() << " nick="
              << c.get_hasNick() << " user=" << c.get_hasUser() << std::endl;

    if (!c.get_isregistered() && c.get_passAccepted() && c.get_hasNick() && c.get_hasUser())
    {
        c.set_isregistered();
		send_response(fd, RPL_WELCOME(_name,c.get_nickname()));
		send_response(fd, RPL_YOURHOST(_name,c.get_nickname()));
		send_response(fd, RPL_CREATED(_name,c.get_nickname(), "today"));
		send_response(fd, RPL_MYINFO(_name,c.get_nickname()));
    }

}

void    Server::Auth_pass(std::string cmd, int fd){
    
    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target PASS = " << cmd << std::endl;
        std::cout << "Processing PASS command" << std::endl;
        if (cmd.empty())
        {
			send_response(fd, ERR_NEEDMOREPARAMS(_name, c.get_nickname(), cmd));
            return;
        }
		if (c.get_isregistered()){
			send_response(fd, ERR_ALREADYREGISTRED(_name,c.get_nickname())); // 462
			return ;
		}
        if (c.get_passAccepted())
            return;
        if (cmd == _password)
        {
            c.set_passAccepted();
            std::cout << "PASS accepted for client " << fd << std::endl;
        }
        else
        {
			send_response(fd, ERR_PASSWDMISMATCH(_name,c.get_nickname()));
        }
}

void    Server::Auth_user(std::string cmd, int fd, std::string hostname, std::string servname, std::string realname){


    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target USER = " << cmd << std::endl;
        std::cout << "Processing USER command" << std::endl;
        if (cmd.empty() || hostname.empty() || servname.empty() || realname.empty())
        {
			send_response(fd, ERR_NEEDMOREPARAMS(_name, c.get_nickname(), "USER"));
            return;
        }
		if (IsuserTaken(cmd)){
			send_response(fd, ERR_ALREADYREGISTRED(_name, c.get_nickname()));
			return;
		}
        c.set_username(cmd);
		c.set_hostname(hostname);
		c.set_servername(servname);
        if (!c.get_servername().empty()){
            _name = c.get_servername();
        }
		c.set_realname(realname);
        c.set_hasUser();
        std::cout << "USER set to: " << cmd << " for client " << fd << std::endl;
}

void    Server::Auth_nick(std::string cmd, int fd){

    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target NICK = " << cmd << std::endl;
    std::cout << "Processing NICK command" << std::endl;
    if (cmd.empty() || cmd == ":")
    {
		send_response(fd, ERR_NONICKNAMEGIVEN(_name,c.get_nickname()));
        return;
    }
    if (!IsvalidNick(cmd))
    {
		send_response(fd, ERR_ERRONEUSNICKNAME(_name,c.get_nickname(), cmd));
        return;
    }

    if (IsNickTaken(cmd))
    {
		send_response(fd, ERR_NICKNAMEINUSE(_name,c.get_nickname(), cmd));
        return;
    }
    c.set_nickname(cmd);
    c.set_hasNick();
    std::cout << "NICK set to: " << cmd << " for client " << fd << std::endl;
}

bool    Server::IsvalidNick(std::string nick){
    
    if (nick[0] == '#' || nick[0] == ':' || isdigit(nick[0]))
        return false;

    for (size_t i = 0; i < nick.size(); i++){
        char c = nick[i];
        if (isalnum(c))
            continue;
        if (c == '[' || c == ']' || 
            c == '{' || c == '}' || 
            c == '\\' || c == '|')
            continue;
        return false;
    }
    return true;
}

bool Server::IsNickTaken(std::string &nick)
{
    for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end();
         it++)
    {
        if (it->second.get_nickname() == nick)
            return true;
    }
    return false;
}

bool Server::IsuserTaken(std::string &user)
{
    for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end();
         it++)
    {
        if (it->second.get_username() == user)
            return true;
    }
    return false;
}

void Server::RemoveClient(int fd)
{
    _clients.erase(fd);
    for (size_t i = 0; i < _fds.size(); i++)
    {
        if (_fds[i].fd == fd)
        {
            _fds.erase(_fds.begin() + i);
            break;
        }
    }
}
