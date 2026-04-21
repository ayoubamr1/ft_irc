#include "../Myserver/server.hpp"
#include "../client/client.hpp"

void Server::invite(int inviter_fd, const std::string &target_nick, const std::string &channel_name)
{
    Channel *chan = getChannel(channel_name);
    if (!chan)
    {

        return;
    }

    Client *target = getClientByNickname(target_nick);
    if (!target)
    {
        return;
    }

    Client &sender = getClientByFd(inviter_fd);
    chan->invite(target->getFd());

    std::string msg_inviter = "341 " + sender.get_nickname() + " " + target_nick + " " + channel_name + "\r\n";
    ::send(sender.getFd(), msg_inviter.c_str(), msg_inviter.length(), 0);

    std::string msg_target = ":" + sender.get_nickname() + " INVITE " + target_nick + " " + channel_name + "\r\n";
    ::send(target->getFd(), msg_target.c_str(), msg_target.length(), 0);
}