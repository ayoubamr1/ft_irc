#include "Bot.hpp"

Bot::Bot(std::string _ip, std::string _pass, int _port) : ip(_ip), pass(_pass), port(_port){
};

void    Bot::connectToserver(){
    fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(fd, (sockaddr*)&addr, sizeof(addr)) < 0){
        std::cout << "Bot connection failled\n";
        exit(1);
    }

    std::string pass = "PASS " + this->pass + "\r\n";
    std::string nick = "NICK bot\r\n";
    std::string user = "USER bot 0 * :bot\r\n";

    send(fd, pass.c_str(), pass.size(), 0);
    send(fd, nick.c_str(), nick.size(), 0);
    send(fd, user.c_str(), user.size(), 0);

    std::cout << "Bot Connected\n";

}

void    Bot::run(){
    while (true){
        listenTOserver();
    }
}


void Bot::listenTOserver()
{
    char buf[1024];

    ssize_t byte = recv(fd, buf, sizeof(buf) - 1, 0);
    if (byte <= 0)
        return;

    buf[byte] = '\0';
    std::string msg = buf;
    
    std::cout << msg;

    if (msg.find("PRIVMSG") == std::string::npos)
        return;

    std::string sender;
    size_t start = 1;
    size_t end = msg.find('!');
    if (end == std::string::npos)
        end = msg.find(' ');

    sender = msg.substr(start, end - start);

    size_t priv = msg.find("PRIVMSG");
    size_t target_start = msg.find(' ', priv) + 1;
    size_t target_end = msg.find(' ', target_start);

    std::string target =
        msg.substr(target_start, target_end - target_start);

    size_t msg_pos = msg.find(" :");
    if (msg_pos == std::string::npos)
        return;

    std::string text = msg.substr(msg_pos + 2);

    if (text == "/bot\r\n" || text == "/bot\n" || text == "/bot" || 
		text == "bot\r\n"  || text == "bot\n"  || text == "bot")
    {
        if (target == "bot")
            SendTime(sender);
    }
}

void Bot::send_response(int fd, const std::string &message)
{
	std::string final_msg = message;
	std::cout << "final msg = " << final_msg << std::endl;
	send(fd, message.c_str(), message.length(), 0);
}

void Bot::SendTime(std::string target)
{

    std::time_t now = std::time(NULL);
    std::tm *tm = std::localtime(&now);

    char buffer[64];

    strftime(buffer, sizeof(buffer),
             "%Y-%m-%d %H:%M:%S", tm);

    std::string reply =
        " PRIVMSG " + target +
        " :Current time: " +
        buffer + "\r\n";
    send(fd, reply.c_str(), reply.size(), 0);
}