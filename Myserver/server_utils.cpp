#include "server.hpp"

Client *Server::getClientByNickname(const std::string &nick)
{
    std::map<int, Client>::iterator it;

    for (it = _clients.begin(); it != _clients.end(); ++it)
    {
        if (it->second.get_nickname() == nick)
            return &it->second;
    }
    return NULL;
}

Client &Server::getClientByFd(int fd)
{
    return _clients[fd];
}

void Server::CloseFds()
{
    std::cout << "passing hereeeee\n";
    for (size_t i = 0; i < _fds.size(); i++)
    {
        // close(_clients[i].getFd());
        close(_fds[i].fd);
    }
}

void Server::printDesigne(){
//       std::cout << "██╗██████╗  ██████╗   ██████╗                      " << std::endl;
// std::cout << "██║██╔══██╗██╔════╝  ██╔════╝  █████╗ ██████╗     " << std::endl;
// std::cout << "██║██████╔╝██║       ██║      ██╔══██╗██╔══██╗    " << std::endl;
// std::cout << "██║██╔══██╗██║       ██║      ███████║██████╔╝    " << std::endl;
// std::cout << "██║██║  ██║╚██████╗  ╚██████╗ ██╔══██║██╔═══╝     " << std::endl;
// std::cout << "╚═╝╚═╝  ╚═╝ ╚═════╝   ╚═════╝ ╚═╝  ╚═╝╚═╝         " << std::endl;


// std::cout << "  ____  ____   _____ " << std::endl;
// std::cout << " |_  _||  _ \\ | ____|" << std::endl;
// std::cout << "   ||  | |_) ||  _|  " << std::endl;
// std::cout << "   ||  |  _ < | |___ " << std::endl;
// std::cout << "  _||_ |_| \\_\\|_____|" << std::endl;
// std::cout << "     IRC SERVER      " << std::endl;



std::cout << "██╗██████╗  ██████╗     ███████╗███████╗██████╗ ██╗   ██╗███████╗██████╗ " << std::endl;
std::cout << "██║██╔══██╗██╔════╝     ██╔════╝██╔════╝██╔══██╗██║   ██║██╔════╝██╔══██╗" << std::endl;
std::cout << "██║██████╔╝██║          ███████╗█████╗  ██████╔╝██║   ██║█████╗  ██████╔╝" << std::endl;
std::cout << "██║██╔══██╗██║          ╚════██║██╔══╝  ██╔══██╗╚██╗ ██╔╝██╔══╝  ██╔══██╗" << std::endl;
std::cout << "██║██║  ██║╚██████╗     ███████║███████╗██║  ██║ ╚████╔╝ ███████╗██║  ██║" << std::endl;
std::cout << "╚═╝╚═╝  ╚═╝ ╚═════╝     ╚══════╝╚══════╝╚═╝  ╚═╝  ╚═══╝  ╚══════╝╚═╝  ╚═╝" << std::endl;
}

void    Server::Sighandler(int sig){
    
    (void)sig;
    std::cout << "Signals received\n";
    Server::_signals = true;
}