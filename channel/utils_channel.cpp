#include "channel.hpp"

const std::string &Channel::get_name() const
{
    return _name;
}

int Channel::count_clients() const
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
            broadcastToChannel(chan.get_name(), RPL_QUIT(nickname,"PART FROM ALL CHANNELS"));            
            chan.remove_client(fd);
            if (chan.count_clients() == 0)
                _channels.erase(tmp);
        }
    }
}