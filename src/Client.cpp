#include "../includes/Client.hpp"

/////////////
Client::Client() : _fd(-1), _buffer("") {}

Client::Client(int fd) : _fd(fd), _buffer("") {}

Client::~Client() {}

/////////////
int Client::getSocket() const {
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