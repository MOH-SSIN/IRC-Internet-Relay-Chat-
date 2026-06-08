#include "../includes/Client.hpp"

/////////////
Client::Client() : _fd(-1), _buffer("") {}

Client::Client(int fd, const std::string &ip) : _fd(fd), _ip(ip), _host(ip), _buffer("") {}

Client::~Client() {}

/////////////
int Client::getSocket() const
{
    return _fd;
}

std::string Client::getBuffer() const {
    return _buffer;
}

void Client::appendToBuffer(const std::string& str) {
    _buffer += str;
}

void Client::clearBuffer() {
    _buffer.clear();
}