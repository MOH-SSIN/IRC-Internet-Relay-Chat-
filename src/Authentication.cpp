#include "../includes/Client.hpp"
#include "../includes/Server.hpp"
#include "../includes/Message.hpp"
#include "../includes/Utils.hpp"

#define PREFIX ":IRCServer "
#define POSTFIX "\r\n" 
#define RPL_WELCOME(sender, msg)               			PREFIX "001 " + sender + " : " + msg + POSTFIX 

int handle_authentication(Client &client, Message msg, Server& server)
{
    (void)client;
    (void)msg;
    (void)server;
    client.envoyerMessage(RPL_WELCOME(client.getNickname(), "KAN 7ABAKE BZAAFE `A AMORTI ZWINA <3`"));
    return (0);
}