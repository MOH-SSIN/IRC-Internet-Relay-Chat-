#include "../includes/Channel.hpp"

Channel::Channel() : name_channel("") {}

Channel::Channel(std::string name) : name_channel(name) {}

Channel::~Channel() {}

std::string Channel::getName() const { 
    return this->name_channel; 
}

const std::vector<Client*>& Channel::getMembers() const { 
    return this->members; 
}

void Channel::addMember(Client* client) {
    if (client && !isMember(client)) {
        this->members.push_back(client);
    }
}

void Channel::removeMember(Client* client) {
    if (!client) return;
    std::vector<Client*>::iterator it;
    for (it = this->members.begin(); it != this->members.end(); ++it) {
        if (*it == client) {
            this->members.erase(it);
            break;
        }
    }
}

bool Channel::isMember(Client* client) {
    if (!client) return false;
    std::vector<Client*>::iterator it;
    for (it = this->members.begin(); it != this->members.end(); ++it) {
        if (*it == client) {
            return true;
        }
    }
    return false;
}

// Envoie le message à tous les membres du canal (sauf à senderFd)
void Channel::broadcast(const std::string &message, int senderFd) {
    std::vector<Client*>::iterator it;
    for (it = this->members.begin(); it != this->members.end(); ++it) {
        // Supposons que ton client a une méthode getFd() pour avoir son socket
        if ((*it)->getSocket() != senderFd) {
            (*it)->envoyerMessage(message);
        }
    }
}

//je doi faire channel pour prowdacst de chngemnt de nick
//je dois faire une boucle dans le whois.cpp pour channels