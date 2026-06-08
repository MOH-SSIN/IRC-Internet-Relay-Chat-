#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "../includes/Utils.hpp"

class Client
{
    private :
        /////////////
        int         _fd;
        std::string _ip;
        std::string _host;
        std::string _buffer;

    public :
        /////////////
        Client();
        Client(int fd, const std::string &ip);
        ~Client();

        /////////////

        int                getSocket() const;
        
        std::string        getBuffer() const;
        void               appendToBuffer(const std::string& str);
        void               clearBuffer();

};


#endif