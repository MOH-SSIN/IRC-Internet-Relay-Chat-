#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>//pour : cin, cout
#include <string>//pour : string
#include <cstdlib>//
#include <vector>//vector
#include <csignal>//pour signal
#include <poll.h>//pour : poll , struct pollfd

#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define AAA    "\033[21m"
#define RESET   "\033[0m"

bool parseArguments(int argc, char **argv);

#endif