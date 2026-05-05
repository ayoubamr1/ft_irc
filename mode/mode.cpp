#include "../Myserver/server.hpp"

std::vector<std::string> split(const std::string &input)
{
    std::stringstream ss(input);
    std::string segment;
    std::vector<std::string> seglist;

    while (ss >> segment)
    {
        seglist.push_back(segment);
    }
    return seglist;
}

int Server::mode_helper(std::string target, const int fd)
{
    if (target.empty())
    {
        send_response(fd, ERR_NEEDMOREPARAMS(_name, _clients[fd].get_nickname(), "MODE"));
        return -1;
    }
    if (_channels.find(target) == _channels.end())
    {
        send_response(fd, ERR_NOSUCHCHANNEL(_name, _clients[fd].get_nickname(), target[0]));
        return -1;
    }
    if (!_channels[target].is_member(fd))
    {
        send_response(fd, ERR_NOTONCHANNEL(_clients[fd].get_nickname(), target[0]));
        return -1;
    }
    return 0;
}

bool valid_limit(const std::string &arg, Channel &channel)
{
    for (size_t i = 0; i < arg.size(); i++)
    {
        if (!std::isdigit(arg[i]))
            return false;
    }
    long num = std::atol(arg.c_str());
    if (num > INT_MAX || num < 0)
        return false;
    channel.set_limit(num);
    return true;
}

bool valid_pass(const std::string &arg){
    for (size_t i = 0; i < arg.size(); ++i)
    {
        if (!std::isprint(arg[i]))
            return false;
    }
    return true;
}

void Server::mode(const std::string &target, const std::string &line, const int fd)
{
    bool adding = true;
    bool change = false;
    size_t arg_index = 1;

    std::vector<std::string> args = split(line);
    if (mode_helper(target, fd) == -1)
        return;
    if (!args.size())
    {
        std::pair<std::string, std::string> _pair = _channels[target].get_modes();
        send_response(fd, RPL_CHANNELMODEIS(_name, _clients[fd].getPrefix(), target, _pair.first, _pair.second));
        return;
    }
    if (!_channels[target].is_operator(_clients[fd].get_nickname()))
    {
        send_response(fd, ERR_CHANOPRIVSNEEDED(_name, _clients[fd].get_nickname(), target));
        return;
    }
    std::string mode_str = args[0];
    std::string applied_modes = "";
    std::string applied_params = "";
    char last_sign = 0;
    for (size_t i = 0; i < mode_str.size(); ++i)
    {
        char mode_char = mode_str[i];
        if (mode_char == '+')
        {
            adding = true;
            continue;
        }
        if (mode_char == '-')
        {
            adding = false;
            continue;
        }
        else
        {
            switch (mode_char)
            {
            case 'i':
                if (adding)
                    _channels[target].add_mode('i', "");
                else
                    _channels[target].remove_mode('i');
                change = true;
                break;
            case 'k':
                if (adding)
                {
                    if (arg_index < args.size() && valid_pass(args[arg_index]))
                    {
                        _channels[target].add_mode('k', args[arg_index]);
                        applied_params += args[arg_index] + " ";
                        ++arg_index;
                        change = true;
                    }
                }
                else
                {
                    _channels[target].remove_mode('k');
                    change = true;
                }
                break;
            case 'l':
                if (adding)
                {
                    if (arg_index < args.size() && valid_limit(args[arg_index], _channels[target]))
                    {
                        _channels[target].add_mode('l', args[arg_index]);
                        applied_params += args[arg_index] + " ";
                        ++arg_index;
                        change = true;
                    }
                }
                else
                {
                    _channels[target].remove_mode('l');
                    _channels[target].set_limit(0);
                    change = true;
                }
                break;
            case 'o':
                if (arg_index < args.size())
                {
                    if (adding)
                    {
                        _channels[target].add_mode('o', args[arg_index]);
                        applied_params += args[arg_index] + " ";
                    }
                    else
                        _channels[target].remove_mode('o', args[arg_index]);
                    ++arg_index;
                    change = true;
                }
                break;
            case 't':
                if (adding)
                    _channels[target].add_mode('t', "");
                else
                    _channels[target].remove_mode('t');
                change = true;
                break;
            default:
                send_response(fd, ERR_UNKNOWNMODE(_name, _clients[fd].get_nickname(), mode_char));
                break;
            }
            if (change)
            {
                char current_sign = adding ? '+' : '-';
                if (current_sign != last_sign)
                {
                    applied_modes += current_sign;
                    last_sign = current_sign;
                }
                applied_modes += mode_char;
            }
        }
    }
    if (!applied_modes.empty())
    {
        send_response(fd, RPL_CHANNELMODEIS(_name, _clients[fd].getPrefix(), target, applied_modes, applied_params));
        _channels[target].broadcast(fd, RPL_CHANNELMODEIS(_name, _clients[fd].getPrefix(), target, applied_modes, applied_params));
    }
}