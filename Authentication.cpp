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

void	Server::ProcessAuth(int fd, std::string data, size_t index){
    
    // State 0: Waiting for NICK
    if (_clients[index].GetAuthState() == 0){
        if (data.substr(0, 4) == "NICK"){
            std::string nick = data.substr(5);
            nick.erase(nick.find_last_not_of("\r\n") + 1);
            
            if (IsNickTaken(nick)){
                send(fd, ":server 433 * ERROR :Nickname already in use\r\n", 48, 0);
                return;
            }
            _clients[index].set_nickname(nick);
            _clients[index].SetAuthState(1);  // Move to state 1
            std::cout << "Client " << fd << " NICK: " << nick << std::endl;
        }
        else{
            send(fd, ":server 451 ERROR :Send NICK first\r\n", 37, 0);
        }
    }
    // State 1: Waiting for USER
    else if (_clients[index].GetAuthState() == 1){
        if (data.substr(0, 4) == "USER"){
            std::string user = data.substr(5);
            user.erase(user.find_last_not_of("\r\n") + 1);
            
            _clients[index].set_username(user);
            _clients[index].SetAuthState(2);  // Move to state 2
            std::cout << "Client " << fd << " USER: " << user << std::endl;
        }
        else{
            send(fd, ":server 451 ERROR :Send USER after NICK\r\n", 42, 0);
        }
    }
    // State 2: Waiting for PASS
    else if (_clients[index].GetAuthState() == 2){
        if (data.substr(0, 4) == "PASS"){
            std::string pass = data.substr(5);
            pass.erase(pass.find_last_not_of("\r\n") + 1);
            
            if (pass == this->_password){
                _clients[index].SetAuthState(3);  // Move to state 3 (AUTHENTICATED)
                _clients[index].set_isregistered(true);
                send(fd, ":server 001 WELCOME to IRC\r\n", 29, 0);
                std::cout << "Client " << fd << " AUTHENTICATED\n" << std::endl;
            }
            else{
                send(fd, ":server 464 ERROR :Invalid password\r\n", 38, 0);
                std::cout << "Client " << fd << " FAILED authentication\n" << std::endl;
            }
        }
        else{
            send(fd, ":server 451 ERROR :Send PASS\r\n", 30, 0);
        }
    }
    // State 3: Already authenticated
    else if (_clients[index].GetAuthState() == 3){
        // Handle normal IRC commands here
        std::cout << "Client " << fd << " Command: " << data << std::endl;
    }
}

bool Server::IsNickTaken(std::string nick){
    for (size_t i = 0; i < _clients.size(); i++){
        if (_clients[i].get_nickname() == nick)
            return true;
    }
    return false;
}

void Server::RemoveClient(int fd){
    for (size_t i = 0; i < _clients.size(); i++){
        if (_clients[i].getFd() == fd){
            _clients.erase(_clients.begin() + i);
            break;
        }
    }
    for (size_t i = 0; i < fds.size(); i++){
        if (fds[i].fd == fd){
            fds.erase(fds.begin() + i);
            break;
        }
    }
}
