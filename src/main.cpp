#include <iostream>
#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"

void process_signal()
{
    signal(SIGPIPE, SIG_IGN);
    signal(SIGINT, Server::handle_signal);
    signal(SIGQUIT, Server::handle_signal);

}

int main(int argc, char **argv)
{
    // int port;
    // std::string password;

    if (!parseArguments(argc, argv))
        return (1);
    try
    {
        process_signal();
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << "\n";
    }
    

    std::cout << GREEN "Port: " << argv[1] << std::endl;
    std::cout << GREEN "Password: " << argv[2] << std::endl;

    // Server server(port, password);
    // server.start();

    return 0;
}