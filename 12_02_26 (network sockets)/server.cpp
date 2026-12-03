#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <bits/stdc++.h>
#include "suit.h"

const int BACKLOG = 10;
std::string getFormatStr(suitType suit);

int main(int argc, char *argv[])
{
    int sockfd;
    int clientfd;
    addrinfo hints;
    addrinfo *servInfo;
    addrinfo *p;
    int rv;
    int yes = 1; // reuse port
    socklen_t sin_size;
    sockaddr_storage thier_addr;
    char s[INET_ADDRSTRLEN];
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE; // use my IP
    try
    {
        rv = getaddrinfo(NULL, "9431", &hints, &servInfo);
        if (rv != 0)
        {
            throw std::runtime_error("getaddrinfo error");
        }
        sockfd = socket(servInfo->ai_family, servInfo->ai_socktype, servInfo->ai_protocol);
        if (sockfd == -1)
        {
            throw std::invalid_argument("There was an error creating the socket.");
        }
        setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
        rv = bind(sockfd, servInfo->ai_addr, servInfo->ai_addrlen);
        if (rv == -1)
        {
            close(sockfd);
            throw std::invalid_argument("Server is unable to bind.");
        }
        rv = listen(sockfd, BACKLOG);
        if (rv == -1)
        {
            close(sockfd);
            throw std::invalid_argument("Server is unable to listen.");
        }
        std::cout << "Server: waiting for connections..." << std::endl;
        int i = 0;
        while (i < 3)
        {
            sin_size = sizeof(thier_addr);
            clientfd = accept(sockfd, (sockaddr *)&thier_addr, &sin_size);
            if (clientfd == -1)
            {
                close(sockfd);
                throw std::invalid_argument("Error accepting client.");
            }
            inet_ntop(thier_addr.ss_family, &((struct sockaddr_in *)&thier_addr)->sin_addr, s, sizeof(s));
            std::cout << "Server: got connection from " << s << std::endl;
            u_int32_t val;
            rv = recv(clientfd, &val, sizeof(val), 0);
            if (rv == sizeof(val))
            {
                val = ntohl(val);
                std::cout << "receiving: " << val << std::endl;
                suitType suit = static_cast<suitType>(val);
                std::string response = getFormatStr(suit);
                val = htonl(response.length());
                rv = send(clientfd, &val, sizeof(val), 0);
                rv = send(clientfd, response.c_str(), response.length(), 0);
            }
            close(clientfd);
            i++;
        }

        close(sockfd);
    }
    catch (const std::runtime_error &e)
    {
        std::cout << e.what() << " " << gai_strerror(rv) << '\n';
    }
    catch (const std::invalid_argument &e)
    {
        std::cerr << e.what() << ": " << strerror(errno) << '\n';
    }
}

std::string getFormatStr(suitType suit)
{
    static std::map<suitType, std::string> suitColors = {{suitType::HEARTS, "\033[1m\033[107;31m"},
                                                         {suitType::DIAMONDS, "\033[1m\033[107;31m"},
                                                         {suitType::CLUBS, "\033[1m\033[38;5;212m"},
                                                         {suitType::SPADES, "\033[1m\033[107;30m"}};
    return suitColors[suit];
}
