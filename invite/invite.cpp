#include "../Myserver/server.hpp"
#include "../client/client.hpp"

void Server::invite(int fd, const std::string &target_nick, const std::string &channel_name)
{
    if (target_nick.empty() || channel_name.empty())
    {
        send_response(fd,ERR_NEEDMOREPARAMS(_name,_clients[fd].get_nickname(),"INVITE"));
        return ;
    }
    Channel *chan = getChannel(channel_name);
    if (!chan)
    {
        send_response(fd, ERR_NOSUCHCHANNEL(_name,_clients[fd].get_nickname(), channel_name));
        return;
    }
    if (!chan->is_member(fd))
    {
        send_response(fd,ERR_NOTONCHANNEL(_clients[fd].get_nickname(),channel_name));
        return ;
    }
    Client *target = getClientByNickname(target_nick);
    if (!target)
    {
        send_response(fd, ERR_NOSUCHNICK(_name,target_nick, channel_name));
        return;
    }
    if (chan->is_member(target->getFd()))
    {
        send_response(fd, ERR_USERONCHANNEL(_clients[fd].get_nickname(), target_nick, channel_name));
        return;
    }
    if (chan->has_mode('i') && !chan->is_operator(_clients[fd].get_nickname()))
    {
        send_response(fd,ERR_CHANOPRIVSNEEDED(_name,_clients[fd].get_nickname(), channel_name));
        return;
    }
    chan->invite(target->getFd());
    send_response(fd,RPL_INVITING(_clients[fd].get_nickname(), target_nick, channel_name));
    send_response(target->getFd(), CMD_INVITE(_clients[fd].getPrefix(), target_nick, channel_name));
}