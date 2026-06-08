#include "../includes/Client.hpp"

/////////////
// Client::Client() : _fd(-1), _buffer("") {}
Client::Client() : 
    _fd(-1), _ip(""), _host(""), _buffer(""), 
    _nickname(""), _username(""), _realname(""),
    _hasGivenPassword(false), _hasGivenNickname(false), _hasGivenUsername(false), _isAuthenticated(false) 
{}

// Client::Client(int fd, const std::string &ip) : _fd(fd), _ip(ip), _host(ip), _buffer("") {}
Client::Client(int fd, const std::string &ip) : 
    _fd(fd), _ip(ip), _host(ip), _buffer(""), 
    _nickname(""), _username(""), _realname(""),
    _hasGivenPassword(false), _hasGivenNickname(false), _hasGivenUsername(false), _isAuthenticated(false) 
{}

Client::~Client() {}

/////////////
int Client::getSocket() const { return _fd; }

std::string Client::getIp() const { return _ip; }

std::string Client::getHost() const { return _host; }

std::string Client::getBuffer() const { return _buffer; }

void Client::appendToBuffer(const std::string& str) { _buffer += str; }

void Client::clearBuffer() { _buffer.clear(); }

///