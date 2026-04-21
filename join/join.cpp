#include "../Myserver/server.hpp"
#include "../Myserver/replies.hpp"

// void Server::join(int fd, const std::string &channelName, Client &client)
// {
//     if (channelName[0] != '#')
//     {
//         return;
//     }

//     if (_channels.find(channelName) == _channels.end())
//     {
//         Channel newChan(channelName);
//         newChan.add_client(fd, client.get_nickname());
//         newChan.add_operator(client.get_nickname());
//         _channels[channelName] = newChan;
//     }
//     else
//     {
//         Channel &chan = _channels[channelName];

//         if (chan.is_member(fd))
//         {
//             return;
//         }
//         if (chan.has_mode('k'))
//         {

//         }
//         if (chan.has_mode('l'))
//         {
//             send_response(fd, ERR_CHANNELISFULL(_clients[fd].get_nickname(),channelName));
//             return ;
//         }
//         if (chan.has_mode('i') && !chan.check_invite(fd))
//         {
//             send_response(fd, ERR_INVITEONLYCHAN(_clients[fd].get_nickname(),channelName));
//             return ;
//         }

//         chan.add_client(fd, client.get_nickname());
//     }

//     std::string msg = ":" + client.get_nickname() + " JOIN " + channelName + "\r\n";
//     broadcastToChannel(channelName, msg);
// }

std::string Channel::get_mode_param(char mode) const
{
    std::map<char, std::string>::const_iterator it = _modes.find(mode);

    if (it != _modes.end())
        return it->second;

    return "";
}

void Server::join(int fd, const std::string &channelName, const std::string &pass, Client &client)
{

    std::cout << "channelName : " << channelName << "pass  :" << pass << "\n";

    if (channelName.empty() ||
        (channelName[0] != '#' && channelName[0] != '&'))
        return;
    if (_channels.find(channelName) == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        Channel &chan = _channels[channelName];
        chan.add_client(fd, client.get_nickname());
        chan.add_operator(client.get_nickname());
        std::string msg = ":" + client.get_nickname() + " JOIN " + channelName + "\r\n";
        broadcastToChannel(channelName, msg);
        return;
    }
    Channel &chan = _channels[channelName];
    if (chan.is_member(fd))
        return;

    if (chan.has_mode('k'))
    {
        std::string key = chan.get_mode_param('k');

        if (pass.empty() || pass != key)
        {
            send_response(fd, ERR_BADCHANNELKEY(client.get_nickname(), channelName));
            return;
        }
    }

    if (chan.has_mode('i') && !chan.check_invite(fd))
    {
        send_response(fd, ERR_INVITEONLYCHAN(client.get_nickname(), channelName));
        return;
    }

    if (chan.has_mode('l'))
    {
        std::cout << "get_client_count   : " << chan.get_client_count() << "   get_limit  :  " << chan.get_limit() << "\n";
        if (chan.get_client_count() >= chan.get_limit())
        {
            send_response(fd, ERR_CHANNELISFULL(client.get_nickname(), channelName));
            return;
        }
    }

    chan.add_client(fd, client.get_nickname());

    // if (chan.has_mode('i'))
    //     chan.remove_invite(fd);

    std::string msg = ":" + client.get_nickname() + " JOIN " + channelName + "\r\n";
    broadcastToChannel(channelName, msg);
}