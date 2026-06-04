#include <iostream>
#include "../includes/Utils.hpp"

int main(int argc, char **argv)
{
    int port;
    std::string password;

    if (!parseArguments(argc, argv, port, password))
        return (1);
    try
    {
        
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << "\n";
    }
    

    std::cout << GREEN "Port: " << port << std::endl;
    std::cout << GREEN "Password: " << password << std::endl;

    // Server server(port, password);
    // server.start();

    return 0;
}