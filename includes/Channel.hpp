#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "../includes/Utils.hpp"
#include "../includes/Client.hpp"

class Channel
{
    private :

        std::string                 _nameChannel;
        //liste des membres du channel
        std::vector<Client*>        _members;

    public :

        Channel();
        Channel(std::string name);
        ~Channel();

        std::string                 getName() const;
        void setName(std::string name);
        const std::vector<Client*>& getMembers() const;

        // Fonctions indispensables pour gerer les membres
        void                        addMember(Client* client);
        void                        removeMember(Client* client);
        bool                        isMember(Client* client);

        // La fonction de diffusion dont tu as besoin !
        //senderFd permet d'éviter que celui qui parle reçoive son propre message
        void                        broadcast(const std::string &message, int senderFd);
};

#endif