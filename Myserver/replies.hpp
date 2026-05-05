#ifndef REPLIES_HPP
#define REPLIES_HPP

#include <string>

// =============================================================================
// 1. CONNECTION & REGISTRATION
// =============================================================================

// 001 RPL_WELCOME
#define RPL_WELCOME(name,client) (":" + name + " 001 " + client + " :Welcome to the FT_IRC Network, " + client + "\r\n")

// 002 RPL_YOURHOST
#define RPL_YOURHOST(name,client) (":" + name + " 002 " + client + " :Your host is localhost, running version 1.0\r\n")

// 003 RPL_CREATED
#define RPL_CREATED(name,client, date) (":" + name + " 003 " + client + " :This server was created " + date + "\r\n")

// 004 RPL_MYINFO
#define RPL_MYINFO(name,client) (":" + name + " 004 " + client + " localhost 1.0 io kot\r\n")

// 461 ERR_NEEDMOREPARAMS (Used universally)
#define ERR_NEEDMOREPARAMS(server, client, command) (":" + server + " 461 " + client + " " + command + " :Not enough parameters\r\n")

// 462 ERR_ALREADYREGISTRED
#define ERR_ALREADYREGISTRED(name,client) (":" + name + " 462 " + client + " :Unauthorized command (already registered)\r\n")

// 464 ERR_PASSWDMISMATCH
#define ERR_PASSWDMISMATCH(name,client) (":" + name + " 464 " + client + " :Password incorrect\r\n")

// =============================================================================
// 2. NICKNAME ERRORS
// =============================================================================

// 431 ERR_NONICKNAMEGIVEN
#define ERR_NONICKNAMEGIVEN(name,client) (":" + name + " 431 " + client + " :No nickname given\r\n")

// 432 ERR_ERRONEUSNICKNAME
#define ERR_ERRONEUSNICKNAME(name,client, nick) (":" + name + " 432 " + client + " " + nick + " :Erroneous nickname\r\n")

// 433 ERR_NICKNAMEINUSE
#define ERR_NICKNAMEINUSE(name,client, nick) (":" + name + " 433 " + client + " " + nick + " :Nickname is already in use\r\n")

// =============================================================================
// 3. CHANNEL JOIN & LIST
// =============================================================================

#define RPL_JOIN(prefix, channel) (":" + prefix + " JOIN :" + channel + "\r\n")

#define RPL_NAMREPLY(server, client, channel, users) (":" + server + " 353 " + client + "= " + channel + " : " + users + "\r\n")

#define RPL_ENDOFNAMES(server, client, channel) (":" + server + " 366 " + client + " " + channel + " :End of /NAMES list.\r\n")
// 403 ERR_NOSUCHCHANNEL
#define ERR_NOSUCHCHANNEL(server, client, channel) (":" + server + " 403 " + client + " " + channel + " :No such channel\r\n")

// 405 ERR_TOOMANYCHANNELS
#define ERR_TOOMANYCHANNELS(client, channel) (":localhost 405 " + client + " " + channel + " :You have joined too many channels\r\n")

// 471 ERR_CHANNELISFULL (+l)
#define ERR_CHANNELISFULL(server, client, channel) (":" + server + " 471 " + client + " " + channel + " :Cannot join channel (+l)\r\n")
// 473 ERR_INVITEONLYCHAN (+i)
#define ERR_INVITEONLYCHAN(server, client, channel) (":" + server + " 473 " + client + " " + channel + " :Cannot join channel (+i)\r\n")
// 475 ERR_BADCHANNELKEY (+k)
#define ERR_BADCHANNELKEY(server, client, channel) (":" + server + " 475 " + client + " " + channel + " :Cannot join channel (+k)\r\n")
#define ERR_BADCHANMASK(server, client, channel) (":" + server + " 476 " + client + " " + channel + " :Bad Channel Mask\r\n")
// =============================================================================
// 4. TOPIC
// =============================================================================

// 331 RPL_NOTOPIC
#define RPL_NOTOPIC(server, client, channel) (":" + server + " 331 " + client + " " + channel + " :No topic is set\r\n")

// 332 RPL_TOPIC
#define RPL_TOPIC(server, client, channel, topic) (":" + server + " 332 " + client + " " + channel + " :" + topic + "\r\n")
// 333 RPL_TOPICWHOTIME
#define RPL_TOPICWHOTIME(server, client, channel, nick, setat) (":" + server + " 333 " + client + " " + channel + " " + nick + " " + setat + "\r\n")

// Broadcast Format (Not a numeric)
#define RPL_TOPIC_BROADCAST(source, channel, topic) (":" + source + " TOPIC " + channel + " :" + topic + "\r\n")

// =============================================================================
// 5. MODES (CHANNEL & USER)
// =============================================================================

// 324 RPL_CHANNELMODEIS (Response to "MODE #channel")
#define RPL_CHANNELMODEIS(server, target, channel, mode, param)  (":" + server + " 324 " + target + " " + channel + " " + mode + " " + (mode == "+" ? param=":No modes set" : param) + "\r\n")

// 472 ERR_UNKNOWNMODE
#define ERR_UNKNOWNMODE(server, nickname, mode)	 (":" + server + " 472 " + nickname + " " + mode + " :is not a recognised channel mode" + "\r\n")

// 482 ERR_CHANOPRIVSNEEDED
#define ERR_CHANOPRIVSNEEDED(server, client, channel) (":" + server + " 482 " + client + " " + channel + " :You're not channel operator\r\n")

// =============================================================================
// 6. KICK, INVITE, PART
// =============================================================================

// 341 RPL_INVITING
#define RPL_INVITING(client, nick, channel) (":localhost 341 " + client + " " + nick + " " + channel + "\r\n")

#define CMD_INVITE(sender, target, channel) (":" + sender + " INVITE " + target + " " + channel + "\r\n")
// 441 ERR_USERNOTINCHANNEL (Used for KICK/PART)
#define ERR_USERNOTINCHANNEL(client, nick, channel) (":localhost 441 " + client + " " + nick + " " + channel + " :They aren't on that channel\r\n")

// 442 ERR_NOTONCHANNEL
#define ERR_NOTONCHANNEL(client, channel) (":localhost 442 " + client + " " + channel + " :You're not on that channel\r\n")

// 443 ERR_USERONCHANNEL (Used for INVITE)
#define ERR_USERONCHANNEL(client, nick, channel) (":localhost 443 " + client + " " + nick + " " + channel + " :is already on channel\r\n")

// Broadcast Formats
#define RPL_KICK(source, channel, target, reason) (":" + source + " KICK " + channel + " " + target + " :" + reason + "\r\n")

// =============================================================================
// 7. PRIVMSG & NOTICE
// =============================================================================

// 401 ERR_NOSUCHNICK
#define ERR_NOSUCHNICK(server, client, target) (":" + server + " 401 " + client + " " + target + " :No such nick/channel\r\n") 

// 404 ERR_CANNOTSENDTOCHAN
#define ERR_CANNOTSENDTOCHAN(server, client, channel) (":" + server + " 404 " + client + " " + channel + " :Cannot send to channel\r\n")

// 411 ERR_NORECIPIENT
#define ERR_NORECIPIENT(server, client) (":" + server + " 411 " + client + " :No recipient given (PRIVMSG)\r\n")

// 412 ERR_NOTEXTTOSEND
#define ERR_NOTEXTTOSEND(server, client) (":" + server + " 412 " + client + " :No text to send\r\n")

// Broadcast Format
#define RPL_PRIVMSG(source, target, message) (":" + source + " PRIVMSG " + target + " :" + message + "\r\n")

#define ERR_INPUTTOOLONG(server, client) (":" + server + " 417 " + client +  " :Input line was too long " + "\r\n")

// =============================================================================
// 8. GENERAL / MISC
// =============================================================================

// 421 ERR_UNKNOWNCOMMAND
#define ERR_UNKNOWNCOMMAND(name,client, command) (":" + name + " 421 " + client + " " + command + " :Unknown command\r\n")


// QUIT
#define RPL_QUIT(source, message) (":" + source + " QUIT :Quit: " + message + "\r\n")

// not registered
#define ERR_NOTREGISTERED(server_name, nick) \
    (":" + server_name + " 451 " + (nick.empty() ? "*" : nick) + " :You have not registered\r\n")

#endif