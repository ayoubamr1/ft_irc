#include "server.hpp"

// void	Server::RecvNewData(int fd){
//     char buffer[1024];
//     ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);

//     if (bytes <= 0){
//         std::cout << "Client " << fd << " Disconnected" << std::endl;
//         RemoveClient(fd);
//         close(fd);
//     }
//     else{
//         buffer[bytes] = '\0';

//         // Find and process client authentication
//         for (size_t i = 0; i < _clients.size(); i++){
//             if (_clients[i].getFd() == fd){
//                 ProcessAuth(fd, buffer, i);
//                 break;
//             }
//         }
//     }
// }

void Server::ProcessAuth(int fd, std::string data)
{
    std::cout << ">>> ProcessAuth called with: " << data << std::endl;

    // std::string cmd;
    // std::string arg;

    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    // size_t pos = data.find(' ');
    // if (pos == std::string::npos)
    //     cmd = data;
    // else
    // {
    //     cmd = data.substr(0, pos);
    //     arg = data.substr(pos + 1);
    // }

    // std::cout << "CMD: [" << cmd << "] ARG: [" << arg << "]" << std::endl;

    // if (cmd == "PASS")
    // {
    //     std::cout << "Processing PASS command" << std::endl;
    //     if (arg.empty())
    //     {
    //         std::string msg = ":server 461 PASS :Not enough parameters\r\n";
    //         send(fd, ":server 461 PASS :Not enough parameters\r\n", msg.size(), 0);
    //         return;
    //     }

    //     if (c.get_passAccepted())
    //         return;
    //     if (arg == _password)
    //     {
    //         c.set_passAccepted();
    //         std::cout << "PASS accepted for client " << fd << std::endl;
    //     }
    //     else
    //     {
    //         std::string msg = ":server 464 :Password incorrect\r\n";
    //         send(fd, ":server 464 :Password incorrect\r\n", msg.size(), 0);
    //         // std::cout << "PASS rejected for client " << fd << std::endl;

    //         // shutdown(fd, SHUT_RDWR);
    //         // RemoveClient(fd);
    //         // close(fd);
    //         // return;
    //     }
    // }
    // else if (cmd == "NICK")
    // {
    //     std::cout << "Processing NICK command" << std::endl;
    //     if (arg.empty())
    //     {
    //         std::string msg = ":server 431 :No nickname given\r\n";
    //         send(fd, ":server 431 :No nickname given\r\n", msg.size(), 0);
    //         return;
    //     }
    //     if (IsNickTaken(arg))
    //     {
    //         std::string msg = ":server 433 * :Nickname already in use\r\n";
    //         send(fd, ":server 433 * :Nickname already in use\r\n", msg.size(), 0);
    //         return;
    //     }
    //     c.set_nickname(arg);
    //     c.set_hasNick();
    //     std::cout << "NICK set to: " << arg << " for client " << fd << std::endl;
    // }
    // else if (cmd == "USER")
    // {
    //     std::cout << "Processing USER command" << std::endl;
    //     if (arg.empty())
    //     {
    //         std::string msg = ":server 461 USER :Not enough parameters\r\n";
    //         send(fd, ":server 461 USER :Not enough parameters\r\n", msg.size(), 0);
    //         return;
    //     }
    //     c.set_username(arg);
    //     c.set_hasUser();
    //     std::cout << "USER set to: " << arg << " for client " << fd << std::endl;
    // }

    // else
    // {

    //     std::string msg = ":server 451 :You have not registered\r\n";
    //     send(fd, ":server 451 :You have not registered\r\n", msg.size(), 0);
    //     return;
    // }

    std::cout << "Checking auth: pass=" << c.get_passAccepted() << " nick="
              << c.get_hasNick() << " user=" << c.get_hasUser() << std::endl;

    if (!c.get_isregistered() && c.get_passAccepted() && c.get_hasNick() && c.get_hasUser())
    {
        c.set_isregistered();
        // std::string msg = ":server 001 Welcome to the IRC server\r\n";
        // send(fd, ":server 001 Welcome to the IRC server\r\n", msg.size(), 0);
		send_response(fd, RPL_WELCOME(c.get_nickname()));
		send_response(fd, RPL_YOURHOST(c.get_nickname()));
		send_response(fd, RPL_CREATED(c.get_nickname(), "today"));
		send_response(fd, RPL_MYINFO(c.get_nickname()));
    }

}

void    Server::Auth_pass(std::string cmd, int fd){
    
    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target PASS = " << cmd << std::endl;
    
    // if (cmd == "PASS")
    // {
        std::cout << "Processing PASS command" << std::endl;
        if (cmd.empty())
        {
            // std::string msg = ":server 461 PASS :Not enough parameters\r\n";
            // send(fd, ":server 461 PASS :Not enough parameters\r\n", msg.size(), 0);
			send_response(fd, ERR_NEEDMOREPARAMS(c.get_nickname(), cmd));
            return;
        }
		if (c.get_isregistered()){
			send_response(fd, ERR_ALREADYREGISTRED(c.get_nickname())); // 462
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
            // std::string msg = ":server 464 :Password incorrect\r\n";
            // send(fd, ":server 464 :Password incorrect\r\n", msg.size(), 0);
			send_response(fd, ERR_PASSWDMISMATCH(c.get_nickname()));
        }
    // }
}

void    Server::Auth_user(std::string cmd, int fd){


    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target USER = " << cmd << std::endl;
    // if (cmd == "USER")
    // {
        std::cout << "Processing USER command" << std::endl;
        if (cmd.empty())
        {
            // std::string msg = ":server 461 USER :Not enough parameters\r\n";
            // send(fd, ":server 461 USER :Not enough parameters\r\n", msg.size(), 0);
			send_response(fd, ERR_NEEDMOREPARAMS(c.get_nickname(), "USER"));
            return;
        }
        c.set_username(cmd);
        c.set_hasUser();
        std::cout << "USER set to: " << cmd << " for client " << fd << std::endl;
    // }

}

void    Server::Auth_nick(std::string cmd, int fd){

    std::map<int, Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    std::cout << "target NICK = " << cmd << std::endl;
    // if (cmd == "NICK")
    // {
    std::cout << "Processing NICK command" << std::endl;
    if (cmd.empty())
    {
        // std::string msg = ":server 431 :No nickname given\r\n";
        // send(fd, ":server 431 :No nickname given\r\n", msg.size(), 0);
		send_response(fd, ERR_NONICKNAMEGIVEN(c.get_nickname()));
        return;
    }
    if (!IsvalidNick(cmd))
    {
        //  std::string msg = ":server 432 * " + cmd +
        //                   " :Erroneous nickname\r\n";
        // send(fd, msg.c_str(), msg.size(), 0);
		send_response(fd, ERR_ERRONEUSNICKNAME(c.get_nickname(), cmd));
        return;
    }

    if (IsNickTaken(cmd))
    {
        // std::string msg = ":server 433 * :Nickname already in use\r\n";
        // send(fd, ":server 433 * :Nickname already in use\r\n", msg.size(), 0);
		send_response(fd, ERR_NICKNAMEINUSE(c.get_nickname(), cmd));
        return;
    }
    c.set_nickname(cmd);
    c.set_hasNick();
    std::cout << "NICK set to: " << cmd << " for client " << fd << std::endl;
    // }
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

void Server::RemoveClient(int fd)
{
    // for (size_t i = 0; i < _clients.size(); i++){
    //     if (_clients[i].getFd() == fd){
    //         _clients.erase(_clients.begin() + i);
    //         break;
    //     }
    // }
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
