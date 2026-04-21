#include "Bot.hpp"


int main (int ac, char **av){

    if (ac != 3){
        std::cout << "Usage: ./bot <port> <password>\n";
        return (1);
    }

    int port = std::atoi(av[1]);

    Bot bot("127.0.0.1", av[2], port);

    bot.connectToserver();
    bot.run();

}