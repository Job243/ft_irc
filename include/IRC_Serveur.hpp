/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   IRC_Serveur.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmafueni <jmafueni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 18:52:53 by jmafueni          #+#    #+#             */
/*   Updated: 2026/03/04 18:52:54 by jmafueni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */




#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <arpa/inet.h>
/*utils*/

#include "Client.hpp"


class IRC_Serveur
{
private:
    IRC_Serveur();
    int fd_server;
    std::vector<int> fds_client;
    std::string passwold;
    
public:
    IRC_Serveur(int port, std::string passwold);
    std::string get_password();
    void run();
    ~IRC_Serveur();
};

