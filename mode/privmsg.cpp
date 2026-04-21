#include "../Myserver/server.hpp"

void Server::privmsg(const std::string &receiver, const std::string &line, const int fd)
{
    if (receiver.empty())
    {
        send_response(fd, ERR_NORECIPIENT(_clients[fd].get_nickname()));
        return;
    }
    if (line.empty())
    {
        send_response(fd, ERR_NOTEXTTOSEND(_clients[fd].get_nickname()));
        return;
    }

    if (receiver[0] == '#')
    {
        // std::cout << "sending to a channel\n";
        std::map<std::string, Channel>::const_iterator it = _channels.find(receiver);
        if (it == _channels.end())
        {
            send_response(fd, ERR_NOSUCHCHANNEL(_clients[fd].get_nickname(), receiver));
            return;
        }
        else if (!it->second.is_member(fd))
        {
            send_response(fd, ERR_CANNOTSENDTOCHAN(_clients[fd].get_nickname(), it->first));
            return;
        }
        else
        {
            it->second.broadcast(fd, RPL_PRIVMSG(_clients[fd].get_nickname(), it->first, line));
        }
    }
    else
    {
        // std::cout << "Sending to a user\n";
        for (std::map<int, Client>::const_iterator it = _clients.begin(); it != _clients.end(); ++it)
        {
            if (it->second.get_nickname() == receiver)
            {
                send_response(it->first, RPL_PRIVMSG(_clients[fd].get_nickname(), receiver, line));
                return;
            }
        }
        send_response(fd, ERR_NOSUCHNICK(_clients[fd].get_nickname(), receiver));
    }
}