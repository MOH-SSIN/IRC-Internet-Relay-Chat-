#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "../includes/Utils.hpp"
#include "../includes/Client.hpp"

class Channel
{
    private :

        std::string name_channel;
        std::vector<Client*> members;

    public :

        Channel();
        Channel(std::string name);
        ~Channel();

        std::string getName() const;
        const std::vector<Client*>& getMembers() const;

        // Fonctions indispensables pour gérer les membres
        void addMember(Client* client);
        void removeMember(Client* client);
        bool isMember(Client* client);

        // La fonction de diffusion dont tu as besoin !
        void broadcast(const std::string &message, int senderFd);
};

#endif