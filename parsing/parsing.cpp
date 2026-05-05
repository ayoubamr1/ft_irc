#include "../Myserver/server.hpp"

std::vector<std::string> split_m(const std::string &s, char delim)
{
    std::vector<std::string> result;
    std::stringstream ss(s);
    std::string item;

    while (std::getline(ss, item, delim))
        result.push_back(item);
    return result;
}

void Server::parsing(const int i)
{
    std::map<int, Client>::iterator it = _clients.find(i);
    if (it == _clients.end())
        return;

    Client &c = it->second;
    std::string buffer;
    std::string command;
    std::string target, hostname, servername, realname;
    std::string line;
    size_t pos;
    while ((pos = c.get_buffer().find("\r\n")) != std::string::npos || (pos = c.get_buffer().find("\n")) != std::string::npos)
    {
        buffer = c.get_buffer().substr(0, pos);
        c.erase_buffer(pos + 2);

        std::stringstream ss(buffer);
        ss >> command;
        std::transform(command.begin(), command.end(), command.begin(), ::toupper);
        if (command == "PASS")
        {
            ss >> target;
            Server::Auth_pass(target, i);
            processLine(target, i);
        }
        else if (command == "NICK")
        {
            ss >> target;
            Server::Auth_nick(target, i);
            processLine(target, i);
        }
        else if (command == "USER")
        {
            ss >> target;
            ss >> hostname;
            ss >> servername;
            ss >> std::ws;
            if (ss.peek() == ':')
            {
                ss.ignore();
                std::getline(ss, realname);
            }
            else
                ss >> realname;
            Server::Auth_user(target, i, hostname, servername, realname);
            processLine(target, i);
        }
        else if (c.get_isregistered())
        {
            if (command == "MODE")
            {
                ss >> target;
                std::getline(ss, line);
                mode(target, line, i);
            }
            else if (command == "PRIVMSG")
            {
                ss >> target;
                ss >> std::ws;
                if (ss.peek() == ':')
                {
                    ss.ignore();
                    std::getline(ss, line);
                }
                else
                    ss >> line;
                std::vector<std::string> targets = split_m(target, ',');
                if (!targets.size())
                {
                    privmsg(target, line, i);
                }
                else
                {
                    for (size_t k = 0; k < targets.size(); ++k)
                    {
                        privmsg(targets[k], line, i);
                    }
                }
            }
            else if (command == "TOPIC")
            {
                ss >> target;
                ss >> std::ws;
                if (ss.peek() == ':')
                    std::getline(ss, line);
                else
                    ss >> line;
                topic(target, line, i);
            }
            else if (command == "JOIN")
            {
                std::string channelList;
                std::string keyList;
                ss >> channelList;
                if (channelList.empty())
                {
                    send_response(i, ERR_NEEDMOREPARAMS(_name,c.get_nickname(), "JOIN"));
                    return ;
                }
                if (!(ss >> keyList))
                    keyList = "";
                std::vector<std::string> channels = split_m(channelList, ',');
                std::vector<std::string> keys;
                if (!keyList.empty())
                    keys = split_m(keyList, ',');
                for (size_t j = 0; j < channels.size(); ++j)
                {
                    std::string key = (j < keys.size()) ? keys[j] : "";
                    join(i, channels[j], key, c);
                }
            }
            else if (command == "INVITE")
            {
                ss >> target;
                ss >> line;
                invite(i, target, line);
            }
            else if (command == "KICK")
            {
                std::string channel;
                std::string target;
                std::string reason;

                ss >> channel >> target;
                std::getline(ss, reason);
                if (!reason.empty() && reason[0] == ' ')
                    reason.erase(0, 1);
                if (!reason.empty() && reason[0] == ':')
                    reason.erase(0, 1);
                else
                {
                    std::stringstream s1(reason);
                    s1 >> reason;
                }
                kick(i, channel, target, reason);
            }
            else if (command == "PONG") {
                continue;
            }
            else
            {
                send_response(i, ERR_UNKNOWNCOMMAND(_name,c.get_nickname(), command));
            }
        }
        else
        {
            send_response(i, ERR_NOTREGISTERED(_name, c.get_nickname()));
        }
    }
}
