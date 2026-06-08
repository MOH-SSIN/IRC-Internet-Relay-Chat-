#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "../includes/Utils.hpp"

class Client
{
    private :
        /////////////
        int                 _fd;
        std::string         _ip;
        std::string         _host;
        std::string         _buffer;

    public :
        // --- NOUVEAUX ATTRIBUTS D'AUTHENTIFICATION ---
        std::string         _nickname;
        std::string         _username;
        std::string         _realname;

        bool                _hasGivenPassword;
        bool                _hasGivenNickname;
        bool                _hasGivenUsername;
        bool                _isAuthenticated;

        /////////////
        Client();
        Client(int fd, const std::string &ip);
        ~Client();


        /////////////

        int                getSocket() const;
        std::string        getIp() const;
        std::string        getHost() const;
        std::string        getBuffer() const;
        
        void               appendToBuffer(const std::string& str);
        void               clearBuffer();
        void               envoyerMessage(const std::string &message);

        /////////////
        void               setNickname(const std::string &nick);
        std::string        getNickname() const;

        void               setUsername(const std::string &user);
        std::string        getUsername() const;

        void               setRealname(const std::string &real);
        std::string        getRealname() const;

        /////////////
        void               setHasGivenPassword(bool value);
        bool               hasGivenPassword() const;

        void               setHasGivenNickname(bool value);
        bool               hasGivenNickname() const;

        void               setHasGivenUsername(bool value);
        bool               hasGivenUsername() const;

        void               setIsAuthenticated(bool value);
        bool               isAuthenticated() const;
};


#endif