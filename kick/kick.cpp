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
    Channel *chan = getChannel(channel_name);
    if (!chan)
    {
        send_response(fd, ERR_NOSUCHCHANNEL(_clients[fd].get_nickname(), channel_name));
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
        send_response(fd, ERR_NOSUCHNICK(target_nick, channel_name));
        return;
    }

    if (!chan->is_member(target->getFd()))
    {
        send_response(fd, ERR_USERNOTINCHANNEL(_clients[fd].get_nickname(), target_nick, channel_name));
        return;
    }

    if (!chan->is_operator(_clients[fd].get_nickname()))
    {
        send_response(fd, ERR_CHANOPRIVSNEEDED(_clients[fd].get_nickname(), channel_name));
        return;
    }

    Client &kicker = _clients[fd];

    std::string msg = ":" + kicker.get_nickname() + " KICK " +
                      channel_name + " " + target_nick;

    if (!reason.empty())
        msg += " :" + reason;

    chan->broadcast(fd, msg);
    chan->removeClient(target->getFd());
}
