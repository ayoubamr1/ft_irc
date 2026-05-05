#include "../channel/channel.hpp"
#include "../client/client.hpp"

void Channel::removeClient(int fd)
{
    std::map<int, std::string>::iterator it = _clients.find(fd);
    if (it != _clients.end())
        _clients.erase(it);
}

void Server::kick(int fd, const std::string &channel_name, const std::string &target_nick, const std::string &reason)
{
    if (target_nick.empty() || channel_name.empty())
    {
        send_response(fd,ERR_NEEDMOREPARAMS(_name,_clients[fd].get_nickname(),"KICK"));
        return ;
    }
    if ((channel_name[0] != '#' && channel_name[0] != '&'))
    {
        send_response(fd, ERR_BADCHANMASK(_name,_clients[fd].get_nickname(), channel_name));
        return;
    }
    Channel *chan = getChannel(channel_name);
    if (!chan)
    {
        send_response(fd, ERR_NOSUCHCHANNEL(_name, _clients[fd].get_nickname(), channel_name));
        return;
    }
    if (!chan->is_member(fd))
    {
        send_response(fd, ERR_NOTONCHANNEL(_clients[fd].get_nickname(), channel_name));
        return;
    }

    Client *target = getClientByNickname(target_nick);
    if (!target)
    {
        send_response(fd, ERR_NOSUCHNICK(_name, target_nick, channel_name));
        return;
    }
    if (!chan->is_member(target->getFd()))
    {
        send_response(fd, ERR_USERNOTINCHANNEL(_clients[fd].get_nickname(), target_nick, channel_name));
        return;
    }

    if (!chan->is_operator(_clients[fd].get_nickname()))
    {
        send_response(fd, ERR_CHANOPRIVSNEEDED(_name, _clients[fd].get_nickname(), channel_name));
        return;
    }
    if (reason.empty())
        broadcastToChannel(channel_name, RPL_KICK(_clients[fd].getPrefix(),channel_name,target_nick,"NO REASON"));
    else
        broadcastToChannel(channel_name, RPL_KICK(_clients[fd].getPrefix(),channel_name,target_nick,reason));
    chan->removeClient(target->getFd());
    if (chan->count_clients() == 0)
        _channels.erase(channel_name);
        
}
