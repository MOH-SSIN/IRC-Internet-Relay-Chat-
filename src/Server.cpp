#include "../includes/Server.hpp"
#include "../includes/Utils.hpp"

bool Server::signal_flag = false;
void Server::handle_signal(int signo)
{
    (void)signo;
    std::cout << std::endl << "[INFO] Signal Received!" << std::endl;
    Server::signal_flag = true;
}

// Server::Server() {} 
Server::Server(){}

Server::Server(int port, std::string password)
{
    this->_port = port;
    this->_password = password;
}

void Server::initServer()
{
    
}