#include "../includes/Client.hpp"
#include "../includes/Server.hpp"
#include "../includes/Message.hpp"
#include "../includes/Utils.hpp"
#include "../includes/IrcReply.hpp"

// #define PREFIX ":IRCServer "
// #define POSTFIX "\r\n" 
// #define RPL_WELCOME(sender, msg) (":ewbwef 001 " + sender + " :" + msg + POSTFIX)

void verify_password(const std::string password, Message msg, Client &client)
{
    if (msg.args.empty())
    {
        client.envoyerMessage(ERR_NEEDMOREPARAMS("*" ,"PASS"));
        return ;
    }
    if (msg.args[0] == password)
        client._hasGivenPassword = true;
    else
    {
        client._hasGivenPassword = false;
        client.envoyerMessage(ERR_PASSWDMISMATCH("*"));
        // client.envoyerMessage(ERR_PASSWDMISMATCH(client.getNickname()));
    }
}

void verify_names (Client& c, Message msg, std::map<int, Client>& allClients)
{
    (void)allClients;
    (void)c;
    (void)msg;
    if (msg.command == "USER")
    {

    }
    else if (msg.command == "USER")
    {
        if (c._hasGivenUsername)
        {
            c.envoyerMessage(ERR_ALREADYREGISTRED(c.getNickname()));
            return;
        }
        
    }
}

int handle_authentication(Client &client, Message msg, Server& server)
{
    if (client.isAuthenticated() == true)
    {
        if (msg.command == "PASS" || msg.command == "USER")
        {
            client.envoyerMessage(ERR_ALREADYREGISTRED(client.getNickname()));
            return 1;
        }
        else if (msg.command == "NICK")
        {
            // UpdateNickname(client, server, msg, server.getAllClients());
            return 1;
        }
        return 0; // Passe le relais aux autres commandes de parse_message (JOIN, PRIVMSG...)
    }
    if (!client.hasGivenPassword() && msg.command != "PASS")
    {
        client.envoyerMessage(ERR_NOTREGISTERED("*", "You have not registered - PASS required first"));
        return (1);
    }
    if (msg.command == "PASS")
    {
        verify_password(server.getPassword(), msg, client);
    }
    if (client.hasGivenPassword())
    {
        if (msg.command == "NICK" || msg.command == "USER")
        {
            verify_names(client, msg, server.getAllClients());
        }
    }
    if (!client.isAuthenticated() && client._hasGivenPassword &&
        client._hasGivenNickname && client._hasGivenUsername)
    {
        client.setIsAuthenticated(true);
        std::string message = RPL_WELCOME(client.getNickname(), " :Welcome to the 1337 Internet Relay Chat Network ");
        client.envoyerMessage(message);
    }
    return (1);
}