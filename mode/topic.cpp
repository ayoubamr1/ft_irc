#include "../Myserver/server.hpp"

void Server::topic(const std::string &channelname, const std::string &line, const int fd)
{
    std::map<std::string, Channel>::iterator it = _channels.find(channelname);

    if (channelname.empty())
    {
        send_response(fd, ERR_NEEDMOREPARAMS(_clients[fd].get_nickname(), "TOPIC"));
        return;
    }
    if (it == _channels.end())
    {
        send_response(fd, ERR_NOSUCHCHANNEL(_clients[fd].get_nickname(), channelname));
        return;
    }
    if (!it->second.is_member(fd))
    {
        send_response(fd, ERR_NOTONCHANNEL(_clients[fd].get_nickname(), it->first));
        return;
    }
    if (line.empty())
    {
        if (it->second.get_topic().empty())
            send_response(fd, RPL_NOTOPIC(_clients[fd].get_nickname(), it->first));
        else
            send_response(fd, RPL_TOPIC(_clients[fd].get_nickname(), it->first, it->second.get_topic()));
    }
    else
    {
        if (it->second.has_mode('t') && !it->second.is_operator(_clients[fd].get_nickname()))
        {
            send_response(fd, ERR_CHANOPRIVSNEEDED(_clients[fd].get_nickname(), it->first));
            return;
        }
        std::stringstream ss(line);
        std::string tmp;
        ss >> std::ws;
        if (ss.peek() == ':')
        {
            ss.ignore();
            std::getline(ss, tmp);
            it->second.set_topic(tmp);
        }
        else
            it->second.set_topic(line);
        send_response(fd, RPL_TOPIC_BROADCAST(_clients[fd].get_nickname(), it->first, it->second.get_topic()));
        it->second.broadcast(fd, RPL_TOPIC_BROADCAST(_clients[fd].get_nickname(), it->first, it->second.get_topic()));
    }
}