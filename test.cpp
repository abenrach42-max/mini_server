/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:30:36 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/10 14:17:00 by abenrach         ###   ########.fr       */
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
        if ((getaddrinfo(NULL, "4242", &info_addr, &info_socket_addr)) != 0)
            throw std::runtime_error("Error: getaddrinfo fail");
        if (bind(socket_fd, info_socket_addr->ai_addr, info_socket_addr->ai_addrlen) < 0)
        {
            freeaddrinfo(info_socket_addr);
            close(socket_fd);
            throw std::runtime_error("Error: Bind fail");
        }
        freeaddrinfo(info_socket_addr);
        if (listen(socket_fd, SOMAXCONN) < 0)
        {
            close(socket_fd);
            throw std::runtime_error("Error: listen fail");
        }
        
        close(socket_fd);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    return (0);
}