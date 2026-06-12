#include "../includes/Client.hpp"

/////////////
// Client::Client() : _fd(-1), _buffer("") {}
Client::Client() : 
    _fd(-1), _ip(""), _host(""), _buffer(""), 
    _nickname(""), _username(""), _realname(""), _servername(IRC_SERVER_PREFIX) ,
    _hasGivenPassword(false), _hasGivenNickname(false), _hasGivenUsername(false), _isAuthenticated(false) 
{}

// Client::Client(int fd, const std::string &ip) : _fd(fd), _ip(ip), _host(ip), _buffer("") {}
Client::Client(int fd, const std::string &ip) : 
    _fd(fd), _ip(ip), _host(ip), _buffer(""), 
    _nickname(""), _username(""), _realname(""), _servername(IRC_SERVER_PREFIX) ,
    _hasGivenPassword(false), _hasGivenNickname(false), _hasGivenUsername(false), _isAuthenticated(false) 
{}

Client::~Client() {}

// Getters / Setters de base
int Client::getSocket() const { return _fd; }

std::string Client::getIp() const { return _ip; }

std::string Client::getHost() const { return _host; }

std::string Client::getBuffer() const { return _buffer; }

void Client::appendToBuffer(const std::string& str) { _buffer += str; }

void Client::clearBuffer() { _buffer.clear(); }

// --- IMPLEMENTATION DES NOUVELLES FONCTIONS ---
void Client::setNickname(const std::string &nick) { _nickname = nick; }
std::string Client::getNickname() const { return _nickname; }

void Client::setUsername(const std::string &user) { _username = user; }
std::string Client::getUsername() const { return _username; }

void Client::setRealname(const std::string &real) { _realname = real; }
std::string Client::getRealname() const { return _realname; }

//
void Client::setHasGivenPassword(bool value) { _hasGivenPassword = value; }
bool Client::hasGivenPassword() const { return _hasGivenPassword; }

void Client::setHasGivenNickname(bool value) { _hasGivenNickname = value; }
bool Client::hasGivenNickname() const { return _hasGivenNickname; }

void Client::setHasGivenUsername(bool value) { _hasGivenUsername = value; }
bool Client::hasGivenUsername() const { return _hasGivenUsername; }

void Client::setIsAuthenticated(bool value) { _isAuthenticated = value; }
bool Client::isAuthenticated() const { return _isAuthenticated; }

void Client::setHostName(const std::string& hostname) { _hostname = hostname; }
std::string Client::getHostName() const { return _hostname; }

void Client::setServerName(const std::string& servername) { _servername = servername; }
std::string Client::getServerName() const { return _servername; }

std::string Client::ClientHostmask() { return (":" + _nickname + "!" + _username + "@" + _ip); }