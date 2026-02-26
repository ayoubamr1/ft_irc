#ifndef SERVER_HPP
#define SERVER_HPP

#include "iostream"
#include "map"
#include "client.hpp"
#include "vector"
#include "sys/socket.h"
#include "netinet/in.h"
#include "poll.h"
#include "fcntl.h"
#include "unistd.h"
#include "cstdlib"
#include "cerrno"
#include "cstring"
#include <arpa/inet.h>

class Server{
    
    private :
        int _socketServ;
        int _port;
        static bool _signals;
        std::string _password;
        // bool		_isregistered;

        std::map<int, Client> _clients;
        //  std::vector<Client> _clients;
        // std::map<std::string, Channel> _channels; /// learn how std::map work;
        std::vector<struct pollfd> fds; // learn how std::vector work;

    public :

        Server();
        ~Server();

        void    CreatServer(int port, std::string pass);
        void    servSocket();
        void    AccNewClient();
        void    RecvNewData(int i);
        // void    Authentication();

        void	ProcessAuth(int fd, std::string data);
        bool    IsNickTaken(std::string &nick);
        void    RemoveClient(int fd);
        void    HundelClientBuffer(int fd);
        void    processLine(std::string &line , int fd);

        void    CloseFds();
        void    ClearClients();


        
};


















#endif