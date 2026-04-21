#include "../channel/channel.hpp"

Channel *Server::getChannel(const std::string &name)
{
    std::map<std::string, Channel>::iterator it;

    it = _channels.find(name);
    if (it != _channels.end())
        return &it->second;
    return NULL;
}
