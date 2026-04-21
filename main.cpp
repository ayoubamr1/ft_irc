#include "Myserver/server.hpp"

int check_input(std::string &arg)
{

    if (arg.empty())
        return -1;
    for (size_t i = 0; i < arg.size(); ++i)
    {
        char c = arg[i];
        if (!std::isprint(c) || c == ' ')
            return -1;
    }
    return 0;
}

int check_port(std::string &str)
{
    if (str.empty())
        return -1;
    for (size_t i = 0; i < str.size(); ++i)
    {
        char c = str[i];
        if (!std::isdigit(c))
            return -1;
    }
    return 0;
}

int main(int ac, char **av)
{
    Server server;
    if (ac != 3)
    {
        std::cout << "Invalid input." << std::endl;
        return -1;
    }
    try {
        std::string str_port = av[1];
        if (check_port(str_port) == -1){
            throw std::runtime_error("Invalid input");
        }
        int port = std::atoi(av[1]);
        std::string str = av[2];
        signal(SIGINT, Server::Sighandler);
        signal(SIGQUIT, Server::Sighandler);
        signal(SIGPIPE, Server::Sighandler);
        // signal(SIGPIPE, SIG_IGN);
        // 1024 and 65535
        if (port > 65535 || port < 1024 || check_input(str))
        {
            // std::cout << "Invalid input." << std::endl;
            // return -1;
            throw std::runtime_error("Invalid input");
        }
        server.printDesigne();
        server.CreatServer(port, av[2]);
    }
    catch (std::exception &err)
    {
        server.CloseFds();
        std::cout << err.what() << std::endl;
    }
    return 0;
}
