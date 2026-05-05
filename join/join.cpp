#include "../Myserver/server.hpp"
#include "../Myserver/replies.hpp"



std::string Channel::get_pass(char mode) const
{
    std::map<char, std::string>::const_iterator it = _modes.find(mode);

    if (it != _modes.end())
        return it->second;
    return "";
}
std::string Channel::chan_users() const
{
    std::string result;

    for (std::map<int, std::string>::const_iterator it = _clients.begin();it != _clients.end(); ++it)
    {
        if (!result.empty())
            result += " ";
        result += it->second; 
    }
    return result;
}

void Channel::remove_invite(int fd)
{
    _invite.erase(fd);
}

void Server::join(int fd, const std::string &channelName, const std::string &pass, Client &client)
{
    if (channelName == "0")
    {
        quit(fd);
        return ;
    }
    if ((channelName[0] != '#' && channelName[0] != '&'))
    {
        send_response(fd, ERR_BADCHANMASK(_name,client.get_nickname(), channelName));
        return;
    }
    if (_channels.find(channelName) == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        Channel &chan = _channels[channelName];
        chan.add_operator(client.get_nickname());    
    }
    else
    {
        Channel &chan = _channels[channelName];
        if (chan.is_member(fd))
            return;
        if (chan.has_mode('k'))
        {
            std::string key = chan.get_pass('k');
            if (pass.empty() || pass != key)
            {
                send_response(fd, ERR_BADCHANNELKEY(_name,client.get_nickname(), channelName));
                return;
            }
        }
        if (chan.has_mode('i') && !chan.check_invite(fd))
        {
            send_response(fd, ERR_INVITEONLYCHAN(_name,client.get_nickname(), channelName));
            return;
        }
        if (chan.has_mode('l'))
        {
            if (chan.count_clients() >= chan.get_limit())
            {
                send_response(fd, ERR_CHANNELISFULL(_name,client.get_nickname(), channelName));
                return;
            }
        }
    }
    Channel &chan = _channels[channelName];
    chan.add_client(fd, client.get_nickname());
    chan.remove_invite(fd);
    broadcastToChannel(channelName,RPL_JOIN(client.getPrefix(), channelName));
    if (chan.get_topic() != "")
    {
        send_response(fd,RPL_TOPIC(_name, client.getPrefix(), channelName, chan.get_topic()));
        send_response(fd, RPL_TOPICWHOTIME(_name, _clients[fd].get_nickname(), channelName, chan.get_topicSetter(), chan.get_topicTime()));
    }
    send_response(fd,RPL_NAMREPLY(_name, client.get_nickname(), channelName, chan.chan_users()));
    send_response(fd,RPL_ENDOFNAMES(_name, client.get_nickname(), channelName));
}