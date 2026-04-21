#include "channel.hpp"

const std::string &Channel::get_name() const
{
    return _name;
}

int Channel::get_client_count() const
{
    return _clients.size();
}
void Channel::invite(int fd)
{

    _invite.insert(fd);
}

bool Channel::check_invite(int fd)
{
    if (_invite.find(fd) != _invite.end())
        return true;
    return false;
}

void Server::quit(int fd)
{
    std::map<std::string, Channel>::iterator it = _channels.begin();
    std::map<std::string, Channel>::iterator tmp;

    std::string nickname = _clients[fd].get_nickname();

    while (it != _channels.end())
    {
        tmp = it++;
        Channel &chan = tmp->second;

        if (chan.is_member(fd))
        {
            std::string msg = ":" + nickname + " PART " + chan.get_name() + "\r\n";
            broadcastToChannel(chan.get_name(), msg);

            chan.remove_client(fd);

            if (chan.get_client_count() == 0)
                _channels.erase(tmp);
        }
    }
}