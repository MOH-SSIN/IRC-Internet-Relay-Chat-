#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>//pour : cin, cout
#include <string>//pour : string
#include <vector>//vector
#include <csignal>//pour signal
#include <poll.h>//pour : poll , struct pollfd
#include <sys/socket.h> //socket()
#include <netinet/in.h> //struct sockaddr_in
#include <fcntl.h> //
#include <cstdlib> //strtol
#include <unistd.h> //close
#include <map>
#include <arpa/inet.h> // inet_ntoa


#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

bool parseArguments(int argc, char **argv);

#endif