#include "../includes/Client.hpp"
#include "../includes/Server.hpp"
#include "../includes/Message.hpp"
#include "../includes/Utils.hpp"

#define PREFIX ":IRCServer "
#define POSTFIX "\r\n" 
#define RPL_WELCOME(sender, msg) (std::string(PREFIX) + "001 " + sender + " :" + msg + POSTFIX)

int handle_authentication(Client &client, Message msg, Server& server)
{
    (void)client;
    (void)msg;
    (void)server;

    if (msg.command == "NICK")
        client.setNickname(msg.args[0]);

    const std::string text = RPL_WELCOME(client.getNickname(), "KAN 7ABAKE BZAAFE `A AMORTI ZWINA <3`");
    // std::cout << "====>text = " << text << "\n";


    client.envoyerMessage(text);
    // client.envoyerMessage("hhhhhh\r\n");
    return (1);
}