#ifndef SERVER_HPP
#define SERVER_HPP

#include "iostream"
#include "map"
#include "client.hpp"
#include "vector"

class Server{
    
    private :
        int _socketServ;
        int _port;
        static bool _signals;
        std::string _pass;
        std::map<int, Client> _clients;
        std::map<std::string, Channel> _channels; /// learn how std::map work;
        std::vector<struct pullfd> fds; // learn how std::vector work;

    public :
        
}


















#endif