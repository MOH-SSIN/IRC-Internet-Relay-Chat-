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

bool NickNameValide(const Message & msg)
{
    if (msg.args.size() < 1 || msg.args[0].empty())
        return false;

    const std::string& nick = msg.args[0];
    char first = nick[0];

    // premier caractère
    if (!std::isalpha(first) &&
        first != '[' && first != ']' &&
        first != '\\' && first != '`' &&
        first != '^' && first != '{' &&
        first != '}')
        return false;

    // reste du nickname
    for (size_t i = 1; i < nick.length(); i++)
    {
        char c = nick[i];

        if (std::isalnum(c))
            continue;

        if (c == '-' || c == '[' || c == ']' || c == '\\' ||
            c == '`' || c == '^' || c == '{' || c == '}')
            continue;

        return false;
    }

    return true;
}

bool check_Dupplicated(Message msg, std::map<int, Client>& clients)
{
    std::map<int, Client>::iterator it = clients.begin();
    while (it != clients.end())
    {
        if (it->second.getNickname() == msg.args[0] && it->second.isAuthenticated())
        {
            return true;
        }
        ++it;
    }
    return false;
}

void verify_names (Client& c, Message msg, std::map<int, Client>& allClients)
{
    // (void)allClients;
    // (void)c;
    // (void)msg;
    if (msg.command == "NICK")
    {
        if (msg.args.size() < 1 || msg.args[0].empty())
        {
            c.envoyerMessage(ERR_NONICKNAMEGIVEN("*"));
            return ;
        }
        if (!NickNameValide(msg))
        {
            c.envoyerMessage(ERR_ERRONEUSNICKNAME(msg.args[0]));
            return ;
        }
        if (check_Dupplicated(msg, allClients))
        {
            c.envoyerMessage(ERR_NICKNAMEINUSE(msg.args[0]));
            return ;
        }
        c.setNickname(msg.args[0]);
        c._hasGivenNickname = true;
    }
    else if (msg.command == "USER")
    {
        if (c._hasGivenUsername)
        {
            c.envoyerMessage(ERR_ALREADYREGISTRED(c.getNickname()));
            return ;
        }
        if (msg.args.size() < 4)
        {
            c.envoyerMessage(ERR_NEEDMOREPARAMS("*", msg.command));
            // c.envoyerMessage(ERR_NEEDMOREPARAMS(c.getNickname() ,msg.command));
            return ;
        }
        c.setUsername(msg.args[0]);
        c.setHostName(msg.args[1]);
        c.setServerName(msg.args[2]);

        // Extraction propre du REALNAME (qui commence par un ':' et peut contenir des espaces)
        std::string realname;
        if (msg.args[3][0] == ':')
        {
            realname = msg.args[3].substr(1);
            for (size_t j = 4; j < msg.args.size(); j++)//j=4 ou 5 ici!!
            {
                realname += " " + msg.args[j];
            }
        }
        else
        {
            realname = msg.args[3];
        }
        c.setRealname(realname);
        c._hasGivenUsername = true;
    }
}

void UpdateNickname(Client &client, Server &server, Message msg, std::map<int, Client>& clients)
{
    // 1. Verifier si l'argument du nickname est present
    if (msg.args.empty() || msg.args[0].empty())
    {
        client.envoyerMessage(ERR_NONICKNAMEGIVEN(client.getNickname()));
        return;
    }

    // 2. V3rifier si le nouveau nickname respecte la syntaxe RFC
    if (!NickNameValide(msg))
    {
        client.envoyerMessage(ERR_ERRONEUSNICKNAME(msg.args[0]));
        return;
    }

    // 3. Vérifier si le nickname est déjà utilisé par un autre client connecté
    if (check_Dupplicated(msg, clients))
    {
        client.envoyerMessage(ERR_NICKNAMEINUSE(msg.args[0]));
        return;
    }

    // 4. Sauvegarder l'ancien pseudo et appliquer le nouveau
    std::string oldNickname = client.getNickname();
    client.setNickname(msg.args[0]);
    
    // 5. Notifier le client lui-même que son changement est accepté
    // C'est ce message exact qui fait changer le nom dans l'interface de LimeChat !
    std::string confirm = ":" + oldNickname + " NICK " + client.getNickname() + "\r\n";
    client.envoyerMessage(confirm);

    (void)server;
    // 6. Notifier tous les autres usagers qui partagent un Channel avec lui
    // prodcastNickUpdated(server, client, oldNickname);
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
            UpdateNickname(client, server, msg, server.getAllClients());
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
    if (!client.isAuthenticated() && client.hasGivenPassword() &&
        client.hasGivenNickname() && client.hasGivenUsername())
    {
        client.setIsAuthenticated(true);
        std::string message = RPL_WELCOME(client.getNickname(), " :Welcome to the 1337 Internet Relay Chat Network ");
        client.envoyerMessage(message);
    }
    return (1);
}

/* 

    - je dois comprendre pourquoi on vifier le nick dans le USER block
    - regarder les message de Lime chat une fois on enter une nom de nick deja exist !! il afchier deux afichage !! mais netcat
    il afficher selment une message `:Nickname is already in use ` mais LimeChat il afficher 
    21:39 <1337_mohcine> Error(433): Nickname is already in use
    21:39 <1337_mohcine> Error(432): Erroneous nickname
    pourquoi pas une seule message !! comme netcat .

 */