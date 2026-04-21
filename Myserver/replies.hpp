#ifndef REPLIES_HPP
#define REPLIES_HPP

#include <string>

// =============================================================================
// 1. CONNECTION & REGISTRATION
// =============================================================================

// 001 RPL_WELCOME
#define RPL_WELCOME(client) (":localhost 001 " + client + " :Welcome to the FT_IRC Network, " + client + "\r\n")

// 002 RPL_YOURHOST
#define RPL_YOURHOST(client) (":localhost 002 " + client + " :Your host is localhost, running version 1.0\r\n")

// 003 RPL_CREATED
#define RPL_CREATED(client, date) (":localhost 003 " + client + " :This server was created " + date + "\r\n")

// 004 RPL_MYINFO
#define RPL_MYINFO(client) (":localhost 004 " + client + " localhost 1.0 io kot\r\n")

// 461 ERR_NEEDMOREPARAMS (Used universally)
#define ERR_NEEDMOREPARAMS(client, command) (":localhost 461 " + client + " " + command + " :Not enough parameters\r\n")

// 462 ERR_ALREADYREGISTRED
#define ERR_ALREADYREGISTRED(client) (":localhost 462 " + client + " :Unauthorized command (already registered)\r\n")

// 464 ERR_PASSWDMISMATCH
#define ERR_PASSWDMISMATCH(client) (":localhost 464 " + client + " :Password incorrect\r\n")

// =============================================================================
// 2. NICKNAME ERRORS
// =============================================================================

// 431 ERR_NONICKNAMEGIVEN
#define ERR_NONICKNAMEGIVEN(client) (":localhost 431 " + client + " :No nickname given\r\n")

// 432 ERR_ERRONEUSNICKNAME
#define ERR_ERRONEUSNICKNAME(client, nick) (":localhost 432 " + client + " " + nick + " :Erroneous nickname\r\n")

// 433 ERR_NICKNAMEINUSE
#define ERR_NICKNAMEINUSE(client, nick) (":localhost 433 " + client + " " + nick + " :Nickname is already in use\r\n")

// =============================================================================
// 3. CHANNEL JOIN & LIST
// =============================================================================

// 353 RPL_NAMREPLY (The list of users in a channel)
#define RPL_NAMREPLY(client, channel, users) (":localhost 353 " + client + " = " + channel + " :" + users + "\r\n")

// 366 RPL_ENDOFNAMES
#define RPL_ENDOFNAMES(client, channel) (":localhost 366 " + client + " " + channel + " :End of /NAMES list\r\n")

// 403 ERR_NOSUCHCHANNEL
#define ERR_NOSUCHCHANNEL(client, channel) (":localhost 403 " + client + " " + channel + " :No such channel\r\n")

// 405 ERR_TOOMANYCHANNELS
#define ERR_TOOMANYCHANNELS(client, channel) (":localhost 405 " + client + " " + channel + " :You have joined too many channels\r\n")

// 471 ERR_CHANNELISFULL (+l)
#define ERR_CHANNELISFULL(client, channel) (":localhost 471 " + client + " " + channel + " :Cannot join channel (+l)\r\n")

// 473 ERR_INVITEONLYCHAN (+i)
#define ERR_INVITEONLYCHAN(client, channel) (":localhost 473 " + client + " " + channel + " :Cannot join channel (+i)\r\n")

// 475 ERR_BADCHANNELKEY (+k)
#define ERR_BADCHANNELKEY(client, channel) (":localhost 475 " + client + " " + channel + " :Cannot join channel (+k)\r\n")

// =============================================================================
// 4. TOPIC
// =============================================================================

// 331 RPL_NOTOPIC
#define RPL_NOTOPIC(client, channel) (":localhost 331 " + client + " " + channel + " :No topic is set\r\n")

// 332 RPL_TOPIC
#define RPL_TOPIC(client, channel, topic) (":localhost 332 " + client + " " + channel + " :" + topic + "\r\n")

// 333 RPL_TOPICWHOTIME
#define RPL_TOPICWHOTIME(client, channel, nick, timestamp) (":localhost 333 " + client + " " + channel + " " + nick + " " + timestamp + "\r\n")

// Broadcast Format (Not a numeric)
#define RPL_TOPIC_BROADCAST(source, channel, topic) (":" + source + " TOPIC " + channel + " :" + topic + "\r\n")

// =============================================================================
// 5. MODES (CHANNEL & USER)
// =============================================================================

// 324 RPL_CHANNELMODEIS (Response to "MODE #channel")
#define RPL_CHANNELMODEIS(client, channel, modes, args) (":localhost 324 " + client + " " + channel + " " + modes + " " + args + "\r\n")

// 472 ERR_UNKNOWNMODE
#define ERR_UNKNOWNMODE(client, char) (":localhost 472 " + client + " " + char + " :is unknown mode char to me\r\n")

// 482 ERR_CHANOPRIVSNEEDED
#define ERR_CHANOPRIVSNEEDED(client, channel) (":localhost 482 " + client + " " + channel + " :You're not channel operator\r\n")

// 501 ERR_UMODEUNKNOWNFLAG
#define ERR_UMODEUNKNOWNFLAG(client) (":localhost 501 " + client + " :Unknown MODE flag\r\n")

// 502 ERR_USERSDONTMATCH
#define ERR_USERSDONTMATCH(client) (":localhost 502 " + client + " :Cannot change mode for other users\r\n")

// =============================================================================
// 6. KICK, INVITE, PART
// =============================================================================

// 341 RPL_INVITING
#define RPL_INVITING(client, nick, channel) (":localhost 341 " + client + " " + nick + " " + channel + "\r\n")

// 441 ERR_USERNOTINCHANNEL (Used for KICK/PART)
#define ERR_USERNOTINCHANNEL(client, nick, channel) (":localhost 441 " + client + " " + nick + " " + channel + " :They aren't on that channel\r\n")

// 442 ERR_NOTONCHANNEL
#define ERR_NOTONCHANNEL(client, channel) (":localhost 442 " + client + " " + channel + " :You're not on that channel\r\n")

// 443 ERR_USERONCHANNEL (Used for INVITE)
#define ERR_USERONCHANNEL(client, nick, channel) (":localhost 443 " + client + " " + nick + " " + channel + " :is already on channel\r\n")

// Broadcast Formats
#define RPL_KICK(source, channel, target, reason) (":" + source + " KICK " + channel + " " + target + " :" + reason + "\r\n")
#define RPL_PART(source, channel) (":" + source + " PART " + channel + "\r\n")

// =============================================================================
// 7. PRIVMSG & NOTICE
// =============================================================================

// 401 ERR_NOSUCHNICK
#define ERR_NOSUCHNICK(client, target) (":localhost 401 " + client + " " + target + " :No such nick\r\n")

// 404 ERR_CANNOTSENDTOCHAN
#define ERR_CANNOTSENDTOCHAN(client, channel) (":localhost 404 " + client + " " + channel + " :Cannot send to channel\r\n")

// 411 ERR_NORECIPIENT
#define ERR_NORECIPIENT(client) (":localhost 411 " + client + " :No recipient given (PRIVMSG)\r\n")

// 412 ERR_NOTEXTTOSEND
#define ERR_NOTEXTTOSEND(client) (":localhost 412 " + client + " :No text to send\r\n")

// Broadcast Format
#define RPL_PRIVMSG(source, target, message) (":" + source + " PRIVMSG " + target + " :" + message + "\r\n")
#define RPL_NOTICE(source, target, message) (":" + source + " NOTICE " + target + " :" + message + "\r\n")

// =============================================================================
// 8. GENERAL / MISC
// =============================================================================

// 421 ERR_UNKNOWNCOMMAND
#define ERR_UNKNOWNCOMMAND(client, command) (":localhost 421 " + client + " " + command + " :Unknown command\r\n")

// PONG
#define RPL_PONG(source, token) (":" + source + " PONG :" + token + "\r\n")

// QUIT
#define RPL_QUIT(source, message) (":" + source + " QUIT :Quit: " + message + "\r\n")

#endif