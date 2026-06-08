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

        void    initServer();

        void    run();

        void    acceptNewClient();

        void    receiveData(size_t clientFd);
        // Étape 5 : Nettoyage
        void    closeConnection(int fd);

        void disconnectClient(size_t index);
        void removeClient(int index);

        std::map<int , Client> &getAllClients();

};
// void parse_message(const std::string &msg_line, Client &client, Server &server);

#endif