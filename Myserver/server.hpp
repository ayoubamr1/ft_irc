#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <vector>
#include <map>
#include <arpa/inet.h>
#include <sstream>
#include <set>
#include <cctype>
#include <algorithm>
#include <stdlib.h>
#include <climits>
#include "signal.h"
#include <ctime>

#include <errno.h>
#include <stdio.h>

#include "../client/client.hpp"
#include "../channel/channel.hpp"
#include "replies.hpp"


class Channel;
class Bot;

class Server
{

private:
    int _socketServ;
    int _port;
    static bool _signals;
    std::string _password;
    // bool		_isregistered;

    std::map<int, Client> _clients;
    //  std::vector<Client> _clients;
    std::map<std::string, Channel> _channels; /// learn how std::map work;
    std::vector<struct pollfd> _fds;          // learn how std::vector work;

public:
    Server();
    ~Server();

    void CreatServer(int port, std::string pass);
    void servSocket();
    void AccNewClient();
    void RecvNewData(int i);
    // void    Authentication();

    void ProcessAuth(int fd, std::string data);
    bool IsNickTaken(std::string &nick);
    // void    HundelClientBuffer(int fd);
    void processLine(std::string &line, int fd);

    void    Auth_pass(std::string cmd, int fd);
    void    Auth_nick(std::string cmd, int fd);
    void    Auth_user(std::string cmd, int fd);
    bool    IsvalidNick(std::string nick);
    
    void RemoveClient(int fd);
    void CloseFds();
    void ClearClients();
    static void Sighandler(int sig);

        void    printDesigne();

        // MODE Command
        void mode(const std::string &, const std::string &, const int);
        int mode_helper(std::string, const int);

    // TOPIC Command
    void topic(const std::string &, const std::string &, const int);

    // PRIVMSG Command
    void privmsg(const std::string &, const std::string &, const int);

    // Send response
    void send_response(int, const std::string &);

    // Parsing
    void parsing(const int);

    // to return ;
    void join(int fd, const std::string &channelName, const std::string &pass, Client &client);
    void broadcastToChannel(const std::string &chan, const std::string &msg);

    // invite
    void invite(int inviter_fd, const std::string &target_nick, const std::string &channel_name);
    Channel *getChannel(const std::string &name);
    Client *getClientByNickname(const std::string &nick);
    Client &getClientByFd(int fd);
    void kick(int fd, const std::string &channel_name, const std::string &target_nick, const std::string &reason);
    void quit(int fd);

};

#endif