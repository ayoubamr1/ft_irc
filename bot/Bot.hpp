#ifndef BOT_HPP
#define BOT_HPP

#include <iostream>
#include <sys/socket.h>
#include <ctime>
#include <string>
#include <arpa/inet.h>
#include "cstdlib"
#include "../Myserver/server.hpp"




class Bot{

    private : 
        int fd;
        std::string ip;
        std::string pass;
        int         port;

    public :
        Bot(std::string _ip, std::string _pass , int _port);

        void    connectToserver();
        void    listenTOserver();
        void    run();
        void    SendTime(std::string target);
		void 	send_response(int fd, const std::string &message);

};





#endif