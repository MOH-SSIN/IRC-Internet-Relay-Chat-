#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

void handle_join_request(Server &server, Client &client, Message &msg)
{
    (void)server;
    (void)client;
    (void)msg;
}


/*
void handle_join_request(Server &server, Client &client, Message &msg)
{
    (void)server;
    (void)client;
    (void)msg;
    std::string channel_name = msg.args[0];

    // Sécurité de base : un canal IRC doit commencer par #
    if (channel_name[0] != '#')
        channel_name = "#" + channel_name;
    server._channels[channel_name].addMember(&client);

    // 3. Notifier le client que le JOIN a réussi (indispensable pour LimeChat !)
    // Format standard : :pseudo!username@host JOIN :#nom_canal
    std::string join_notif = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getHostName() + " JOIN :" + channel_name + "\r\n";
    client.envoyerMessage(join_notif);

    // // Optionnel pour le test : Envoyer un petit message pour confirmer
    // client.envoyerMessage(":IRCServer 332 " + client.getNickname() + " " + channel_name + " :Canal de test pour le WHOIS !\r\n");
}

pass pass 
nick mohcine
user mohcine 0 * mohcine

mtnsach trj3e public dyal  _channels privete ok 

*/

/* 
    std::string channel_name = msg.args[0];
    std::string join_notif = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getHostName() + " JOIN :" + channel_name + "\r\n";
    client.envoyerMessage(join_notif);}
 */