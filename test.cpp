/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:30:36 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/14 15:24:14 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define _POSIX_C_SOURCE 200112L

#include <iostream>
#include <exception>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstdlib>
#include <unistd.h>
#include <cstring>
#include <string>
#include <netdb.h>

int main(void)
{
    try
    {
        // AF_INET pour un socket IPv4 (AF_INET6 pour un socket IPv6)
        // SOCK_STREAM pour TCP (SOCK_DGRAM pour UDP)
        int socket_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (socket_fd < 0)
            throw std::runtime_error("Error: Creation of socket fail");
        
        addrinfo    info_addr;
        std::memset(&info_addr, 0, sizeof(info_addr));
        info_addr.ai_family = AF_INET;
        info_addr.ai_socktype = SOCK_STREAM;
        info_addr.ai_flags = AI_PASSIVE;
        addrinfo    *info_socket_addr = NULL;
        if ((getaddrinfo(NULL, "6667", &info_addr, &info_socket_addr)) != 0)
            throw std::runtime_error("Error: getaddrinfo fail");
        
        if (bind(socket_fd, info_socket_addr->ai_addr, info_socket_addr->ai_addrlen) < 0)
        {
            freeaddrinfo(info_socket_addr);
            close(socket_fd);
            throw std::runtime_error("Error: Bind fail");
        }
        
        if (listen(socket_fd, SOMAXCONN) < 0)
        {
            freeaddrinfo(info_socket_addr);
            close(socket_fd);
            throw std::runtime_error("Error: listen fail");
        }
        
        sockaddr_storage    client_addr;
        socklen_t           client_len = sizeof(client_addr);
        int client_fd = accept(socket_fd, reinterpret_cast<sockaddr *>(&client_addr), &client_len);
        if (client_fd < 0)
        {
            freeaddrinfo(info_socket_addr);;
            close(socket_fd);
            throw std::runtime_error("Error accept fail");
        }
        std::string read_buffer;
        while (true)
        {
            char buffer[512];
            std::memset(buffer, 0, sizeof(buffer));
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0)
            {
                std::cout << "Le client a quitte" << std::endl;
                break;
            }
            buffer[bytes] = '\0';
            read_buffer += buffer;
            size_t pos;
            while ((pos = read_buffer.find('\n')) != std::string::npos)
            {
                std::string line = read_buffer.substr(0, pos);
                read_buffer.erase(0, pos + 1);
                if (!line.empty() && line[line.size() - 1] == '\r')
                    line.erase(line.size() - 1);
                std::cout << "Commande recu : " << line << std::endl;   
                if (line == "CAP LS 302" || line == "CAP LS")
                {
                    std::string reply = ":server.irc CAP * LS :\r\n";
                    send(client_fd, reply.c_str(), reply.size(), 0);
                }
                if (line == "CAP END")
                    continue;
            }
        }
        freeaddrinfo(info_socket_addr);
        close(client_fd);
        close(socket_fd);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    return (0);
}