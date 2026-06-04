#include "../includes/Server.hpp"
#include "../includes/Utils.hpp"

bool Server::signal_flag = false;
void Server::handle_signal(int signo)
{
    (void)signo;
    std::cout << std::endl << "[INFO] Signal Received!" << std::endl;
    Server::signal_flag = true;
}

Server::Server() {}

Server::~Server() {} 

Server::Server(int port, std::string password)
{
    this->_port = port;
    this->_password = password;
}

void Server::initServer()
{
    struct sockaddr_in addr;

    // 1. Création de la socket
    _serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverSocket == -1)
        throw std::runtime_error("Failed to create socket");
    int enable = 1;
    // 2. Option pour redémarrer vite (REUSEADDR)
    if (setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable)) == -1)
        throw std::runtime_error("Failed to set socket options");
    // 3. Mode NON-BLOQUANT (Exigence sujet)
    if (fcntl(_serverSocket, F_SETFL, O_NONBLOCK) == -1)
        throw std::runtime_error("Failed to set non-blocking mode");

    // 4. Préparation de l'adresse et Bind
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY; // Écoute sur toutes les interfaces
    addr.sin_port = htons(_port);      // Conversion en format réseau (Big Endian)

    if (bind(_serverSocket, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        throw std::runtime_error("Failed to bind socket");

    // 5. Listen
    if (listen(_serverSocket, SOMAXCONN) == -1)
        throw std::runtime_error("Failed to listen");

    // 6. Ajouter la socket au vecteur pollfd
    struct pollfd serverPollFd;
    serverPollFd.fd = _serverSocket;
    serverPollFd.events = POLLIN; // On surveille les nouvelles connexions
    _fds.push_back(serverPollFd);
}