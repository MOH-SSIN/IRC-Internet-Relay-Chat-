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


#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define AAA    "\033[21m"
#define RESET   "\033[0m"

bool parseArguments(int argc, char **argv);

#endif