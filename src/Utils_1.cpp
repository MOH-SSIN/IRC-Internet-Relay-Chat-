#include "../includes/Utils.hpp"

bool isValidPort(const std::string& portStr)
{
    if (portStr.empty())
        return (false);
    for (size_t i = 0; i < portStr.length(); i++)
    {
        if (!std::isdigit(portStr[i]))
            return (false);
    }
    int port = std::atoi(portStr.c_str());
    if (port < 1 || port > 65535)
        return (false);
    return (true);
}

bool parseArguments(int argc, char **argv, int &port, std::string &password)
{
    if (argc != 3)
    {
        std::cerr << RED << "Usage: ./ircserv <port> <password>" << std::endl;
        return (false);
    }
    std::string portStr = argv[1];
    password = argv[2];

    if (!isValidPort(portStr))
    {
        std::cerr << RED << "Error: invalid port (1 - 65535)" << std::endl;
        return (false);
    }
    port = std::atoi(portStr.c_str());
    if (password.empty())
    {
        std::cerr << RED << "Error: password cannot be empty" << std::endl;
        return (false);
    }
    return (true);
}