#ifndef SERVER_HPP
#define SERVER_HPP

#include "../includes/Utils.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/IrcReply.hpp"


class Server
{
    private:
        int                         _port;
        std::string                 _password;
        int                         _serverSocket;
        std::vector<struct pollfd>  _fds;
        std::map<int , Client>      _clients;
        std::map<std::string, Channel> _channels; // La map des canaux pour ton collègue

    public:
        Server();
        Server(int port,std::string password);
        ~Server();

        static void                 handle_signal(int signo);
        static bool                 signal_flag;

        void                        initServer();

        void                        run();

        void                        acceptNewClient();

        void                        receiveData(size_t clientFd);
    
        void                        closeConnection(int fd);

        void                        disconnectClient(size_t index);
        void                        removeClient(int index);

        std::map<int , Client> &    getAllClients();

        int getPort() const;
        const std::string& getPassword() const;
        int getServerSocket() const;

        void printBanner(void);

        Client* findClientByNickname(const std::string& nickname);

        void prodcastNickUpdated(Client &client, const std::string &oldNickname);
        std::map<std::string, Channel>& getChannels();
};

#endif