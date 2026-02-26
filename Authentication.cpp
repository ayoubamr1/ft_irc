#include "server.hpp"

// void	Server::RecvNewData(int fd){
//     char buffer[1024];
//     ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
    
//     if (bytes <= 0){
//         std::cout << "Client " << fd << " Disconnected" << std::endl;
//         RemoveClient(fd);
//         close(fd);
//     }
//     else{
//         buffer[bytes] = '\0';
        
//         // Find and process client authentication
//         for (size_t i = 0; i < _clients.size(); i++){
//             if (_clients[i].getFd() == fd){
//                 ProcessAuth(fd, buffer, i);
//                 break;
//             }
//         }
//     }
// }

void	Server::ProcessAuth(int fd, std::string data){
    std::cout << ">>> ProcessAuth called with: " << data << std::endl;

    std::string cmd;
    std::string arg;
    
    std::map<int,Client>::iterator it = _clients.find(fd);
    if (it == _clients.end())
        return;
    Client &c = it->second;

    size_t pos = data.find(' ');
    if (pos == std::string::npos)
        cmd = data;
    else{
        cmd = data.substr(0, pos);
        arg = data.substr(pos + 1);
    }

    std::cout << "CMD: [" << cmd << "] ARG: [" << arg << "]" << std::endl;

    if (cmd == "PASS"){
        std::cout << "Processing PASS command" << std::endl;
        if (arg.empty()){
            std::string msg = ":server 461 PASS :Not enough parameters\r\n";
            send(fd ,":server 461 PASS :Not enough parameters\r\n", msg.size(), 0);
            return ;
        }

        if (c.get_passAccepted())
            return ;
        if (arg == _password){
            c.set_passAccepted();
            std::cout << "PASS accepted for client " << fd << std::endl;
        }
        else{
            std::string msg = ":server 464 :Password incorrect\r\n";
            send(fd, ":server 464 :Password incorrect\r\n", msg.size(), 0);
            // std::cout << "PASS rejected for client " << fd << std::endl;

            // shutdown(fd, SHUT_RDWR);
            RemoveClient(fd);
            close(fd);
            return;
        }
    }
    else if (cmd == "NICK"){
        std::cout << "Processing NICK command" << std::endl;
        if (arg.empty()){
            std::string msg = ":server 431 :No nickname given\r\n";
            send(fd, ":server 431 :No nickname given\r\n", msg.size(), 0);
            return;
        }
        if (IsNickTaken(arg)){
            std::string msg = ":server 433 * :Nickname already in use\r\n";
            send(fd, ":server 433 * :Nickname already in use\r\n", msg.size(), 0);
            return;
        }
        c.set_nickname(arg);
        c.set_hasNick();
        std::cout << "NICK set to: " << arg << " for client " << fd << std::endl; 
    }
    else if (cmd == "USER"){
        std::cout << "Processing USER command" << std::endl;
        if (arg.empty()){
            std::string msg = ":server 461 USER :Not enough parameters\r\n";
            send(fd, ":server 461 USER :Not enough parameters\r\n", msg.size(), 0);
            return;
        }
        c.set_username(arg);
        c.set_hasUser();
        std::cout << "USER set to: " << arg << " for client " << fd << std::endl;
    }

    else{
        
        std::string msg = ":server 451 :You have not registered\r\n";
        send(fd, ":server 451 :You have not registered\r\n", msg.size(), 0);
        return;
    }

    std::cout << "Checking auth: pass=" << c.get_passAccepted() << " nick=" 
              << c.get_hasNick() << " user=" << c.get_hasUser() << std::endl;

    if (!c.get_isregistered() && c.get_passAccepted()
        && c.get_hasNick() && c.get_hasUser()){
            c.set_isregistered();
            std::string msg = ":server 001 Welcome to the IRC server\r\n";
            send(fd, ":server 001 Welcome to the IRC server\r\n", msg.size(), 0);
    }
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    // State 0: Waiting for NICK
//     if (_clients[index].GetAuthState() == 0){
//         if (data.substr(0, 4) == "NICK"){
//             std::string nick = data.substr(5);
//             nick.erase(nick.find_last_not_of("\r\n") + 1);
            
//             if (IsNickTaken(nick)){
//                 send(fd, ":server 433 * ERROR :Nickname already in use\r\n", 48, 0);
//                 return;
//             }
//             _clients[index].set_nickname(nick);
//             _clients[index].SetAuthState(1);  // Move to state 1
//             std::cout << "Client " << fd << " NICK: " << nick << std::endl;
//         }
//         else{
//             send(fd, ":server 451 ERROR :Send NICK first\r\n", 37, 0);
//         }
//     }
//     // State 1: Waiting for USER
//     else if (_clients[index].GetAuthState() == 1){
//         if (data.substr(0, 4) == "USER"){
//             std::string user = data.substr(5);
//             user.erase(user.find_last_not_of("\r\n") + 1);
            
//             _clients[index].set_username(user);
//             _clients[index].SetAuthState(2);  // Move to state 2
//             std::cout << "Client " << fd << " USER: " << user << std::endl;
//         }
//         else{
//             send(fd, ":server 451 ERROR :Send USER after NICK\r\n", 42, 0);
//         }
//     }
//     // State 2: Waiting for PASS
//     else if (_clients[index].GetAuthState() == 2){
//         if (data.substr(0, 4) == "PASS"){
//             std::string pass = data.substr(5);
//             pass.erase(pass.find_last_not_of("\r\n") + 1);
            
//             if (pass == this->_password){
//                 _clients[index].SetAuthState(3);  // Move to state 3 (AUTHENTICATED)
//                 _clients[index].set_isregistered(true);
//                 send(fd, ":server 001 WELCOME to IRC\r\n", 29, 0);
//                 std::cout << "Client " << fd << " AUTHENTICATED\n" << std::endl;
//             }
//             else{
//                 send(fd, ":server 464 ERROR :Invalid password\r\n", 38, 0);
//                 std::cout << "Client " << fd << " FAILED authentication\n" << std::endl;
//             }
//         }
//         else{
//             send(fd, ":server 451 ERROR :Send PASS\r\n", 30, 0);
//         }
//     }
//     // State 3: Already authenticated
//     else if (_clients[index].GetAuthState() == 3){
//         // Handle normal IRC commands here
//         std::cout << "Client " << fd << " Command: " << data << std::endl;
//     }
// }

}
bool Server::IsNickTaken(std::string &nick){
    for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end();
            it++){
        if (it->second.get_nickname() == nick)
            return true;
    }
    return false;
}

void Server::RemoveClient(int fd){
    // for (size_t i = 0; i < _clients.size(); i++){
    //     if (_clients[i].getFd() == fd){
    //         _clients.erase(_clients.begin() + i);
    //         break;
    //     }
    // }
    _clients.erase(fd);
    for (size_t i = 0; i < fds.size(); i++){
        if (fds[i].fd == fd){
            fds.erase(fds.begin() + i);
            break;
        }
    }
}
