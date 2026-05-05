*This project has been created as part of the 42 curriculum by <mkhallou>[, <ayameur>[, <aymisbah>[...]].



**ft_irc** is a project from the 42 curriculum that consists of implementing a functional IRC (Internet Relay Chat) server in C++.

The goal of this project is to recreate a simplified version of an IRC server that can handle multiple clients simultaneously using sockets and non-blocking I/O. The server must be able to:

- Accept multiple client connections
- Handle authentication (password-based login)
- Manage channels (join, leave, create, delete)
- Relay messages between clients in channels
- Support basic IRC commands (such as `JOIN`, `PART`, `PRIVMSG`, `NICK`, `USER`, etc.)
- Handle disconnections and errors 

This project introduces key concepts such as:
- Network programming (TCP/IP sockets)
- Multiplexing (poll)
- Client-server architecture
- IRC protocol basics
- Concurrent client management


To compile the project, run:

make
./ircserv <port> <password>
nc 127.0.0.1 <port>


PASS <password>
NICK <nickname>
USER <username> 0 * :<realname>

## Resources

### Documentation & References

- RFC 1459 – Internet Relay Chat Protocol  
  https://datatracker.ietf.org/doc/html/rfc1459  

- RFC 2812 – Internet Relay Chat: Client Protocol  
  https://datatracker.ietf.org/doc/html/rfc2812  

- Beej’s Guide to Network Programming  
  https://beej.us/guide/bgnet/  

- Linux `poll` man pages  
  https://man7.org/linux/man-pages/  

- Modern IRC protocol reference  
  https://modern.ircdocs.horse/  



AI was used in this project for the following specific tasks:  

Protocol Research: Interpreting specific IRC numeric replies and command structures.

Macro Optimization: Assisting in the design of efficient C++ macros for standardized protocol responses.

## Feature List

A quick-glance list of what your server actually does:

*   **Authentication**: A server-wide password must be provided via the `PASS` command before any other interaction.
*   **Channel Operations**: Full support for standard commands including `JOIN`, `PART`, `TOPIC`, and `NAMES`.
*   **Channel Modes**: Implementation of specific modes to manage channel behavior:
    *   `i`: Invite-only channel.
    *   `t`: Topic restricted to operators.
    *   `k`: Set a channel key (password).
    *   `o`: Give/take channel operator privilege.
    *   `l`: Set a user limit for the channel.
*   **Client Interaction**: Support for `NICK`, `USER`, and `PRIVMSG` for both private messaging and channel-wide communication.
*   **Operator Powers**: Advanced moderation tools including the `KICK` and `INVITE` commands.