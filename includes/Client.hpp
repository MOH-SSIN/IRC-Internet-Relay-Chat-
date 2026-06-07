#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "../includes/Utils.hpp"

class Client
{
    private :
        /////////////
        int         _fd;
        std::string _buffer;

    public :
        /////////////
        Client();
        Client(int fd);
        ~Client();

        /////////////

        int                getSocket() const;
        int                setSocket() const;
        
        std::string        getBuffer() const;
        void               appendToBuffer(const std::string& str);
        void               clearBuffer();

};


#endif