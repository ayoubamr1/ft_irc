#include "channel.hpp"

Channel::Channel() {}

Channel::Channel(const std::string &name) : _name(name), _limit(0) {}

Channel::~Channel() {}

void Channel::add_client(int fd, const std::string clientname)
{
    _clients[fd] = clientname;
}

void Channel::remove_client(int fd)
{
    _clients.erase(fd);
}

bool Channel::is_member(int fd) const
{
    if (_clients.find(fd) != _clients.end())
        return true;
    return false;
}

bool Channel::is_operator(const std::string &clientname) const
{
    if (_operator.find(clientname) != _operator.end())
        return true;
    return false;
}


bool Channel::is_empty()
{
    return _clients.empty();
}

void Channel::broadcast(int fd, const std::string &message) const
{
    std::string final_msg = message;
    for (std::map<int, std::string>::const_iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        if (fd != it->first)
            send(it->first, final_msg.c_str(), final_msg.length(), 0);
    }
}

void Channel::add_mode(char mode, std::string param)
{
    if ('o' == mode)
        _operator.insert(param);
    else
        _modes[mode] = param;
}

void Channel::remove_mode(char mode, std::string param)
{
    if ('o' == mode)
        _operator.erase(param);
    else
        _modes.erase(mode);
}

std::pair<std::string, std::string> Channel::get_modes() const
{
    std::string mode_str = "+";
    std::string param_str = "";

    for (std::map<char, std::string>::const_iterator it = _modes.begin(); it != _modes.end(); ++it)
    {
        mode_str += it->first;
        if (!it->second.empty())
        {
            if (!param_str.empty())
                param_str += " ";
            param_str += it->second;
        }
    }
    return std::make_pair(mode_str, param_str);
}

std::string Channel::get_topic() const
{
    return _topic;
}

void Channel::set_topic(const std::string &topic)
{
    _topic = topic;
}

bool Channel::has_mode(char mode) const
{
    if (_modes.find(mode) != _modes.end())
        return true;
    return false;
}

void Channel::set_limit(int limit)
{
    _limit = limit;
}

int Channel::get_limit() const
{
    return _limit;
}

void Channel::add_operator(const std::string &nick)
{
    _operator.insert(nick);
}

const std::map<int, std::string> &Channel::getClients() const
{
    return _clients;
}

std::string Channel::get_topicTime() const {
    return _topicTime;
}

void Channel::set_topicTime(const std::string &time){
    _topicTime = time;
}

std::string Channel::get_topicSetter() const {
    return _topicSetter;
}

void Channel::set_topicSetter(const std::string &time){
    _topicSetter = time;
}