#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "../Myserver/server.hpp"

class Channel
{
private:
    std::string _name;
    int _limit;
    std::string _topic;
    std::map<int, std::string> _clients;
    std::map<char, std::string> _modes;
    std::set<std::string> _operator;
    std::set<int> _invite;

public:
    Channel();
    Channel(const std::string &);
    ~Channel();

    void add_client(int, const std::string);
    void remove_client(int);
    bool is_member(int) const;
    bool is_operator(const std::string &) const;
    const std::map<int, std::string> &get_clients() const;

    bool is_empty();
    void broadcast(int, const std::string &) const;

    // Limit
    void set_limit(int);
    int get_limit() const;

    // MODE COMMAND
    void add_mode(char, std::string);
    void remove_mode(char, std::string = "");
    std::pair<std::string, std::string> get_modes() const;
    bool has_mode(char) const;

    // TOPIC Command
    std::string get_topic() const;
    void set_topic(const std::string &);

    ////////////////////////////
    void add_operator(const std::string &nick);
    const std::map<int, std::string> &getClients() const;
    //////////////////////////////////

    //////
    void invite(int fd);
    void removeClient(int fd);
    bool check_invite(int fd);
    std::string get_mode_param(char mode) const;
    int get_client_count() const;
    const std::string &get_name() const;
    /////
};

#endif