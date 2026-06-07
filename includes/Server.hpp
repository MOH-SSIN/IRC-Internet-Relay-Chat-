#ifndef SERVER_HPP
#define SERVER_HPP

#include "../includes/Utils.hpp"
#include "../includes/Client.hpp"

class Server
{
    private:
        int         _port;
        std::string _password;
        int         _serverSocket; // Le FD de la socket "Mère" (listening)
        
        // Le tableau pour poll() : contient tous les FDs à surveiller
        std::vector<struct pollfd> _fds;
        std::map<int , Client> _clients;//

    public:
        Server();
        Server(int port, std::string password);
        ~Server();

        static void handle_signal(int signo);
        static bool signal_flag;

        // Étape 1 : Créer la socket, bind et listen
        void    initServer();
        // Étape 2 : La boucle principale (poll)
        void    run();
        // Étape 3 : Accepter un nouveau client
        void    acceptNewClient();
        // Étape 4 : Lire les données d'un client existant
        void    receiveData(size_t clientFd);
        // Étape 5 : Nettoyage
        void    closeConnection(int fd);

        void disconnectClient(size_t index);
};
void parse_message(const std::string &msg1, Client &client, Server &server);

#endif