/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmafueni <jmafueni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 18:51:52 by jmafueni          #+#    #+#             */
/*   Updated: 2026/03/04 18:51:53 by jmafueni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../include/IRC_Serveur.hpp"

#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <signal.h>



#include <sstream>

static bool parsePort(const char* s, int& out_port) {
    std::istringstream iss(s);
    int p = 0;
    if (!(iss >> p))
        return false;
    char c;
    if (iss >> c)
        return false;
    if (p < 1 || p > 65535)
        return false;
    out_port = p;
    return true;
}


int main(int ac, char** av)
{
    const int DEFAULT_PORT = 6667;
    const std::string DEFAULT_PASS = "0000";

    int port = DEFAULT_PORT;
    std::string pass = DEFAULT_PASS;
    signal(SIGPIPE, SIG_IGN);

    if (ac == 1) {
    } else if (ac == 2){
        if (!parsePort(av[1], port)) {
            std::cerr << "Port invalide : '" << av[1] << "'. Utiliser un entier entre 1 et 65535.\n";
            return 1;
        }
    } else if (ac == 3) {
        if (!parsePort(av[1], port)) {
            std::cerr << "Port invalide : '" << av[1] << "'. Utiliser un entier entre 1 et 65535.\n";
            return 1;
        }
        pass = av[2];
    } else {
        std::cerr << "Usage:\n";
        std::cerr << "  " << av[0] << "                # lance avec port 6667 et pass 0000\n";
        std::cerr << "  " << av[0] << " <port>         # lance avec <port> et pass 0000\n";
        std::cerr << "  " << av[0] << " <port> <pass>  # lance avec <port> et <pass>\n";
        return 1;
    }

    std::cout << "port = " << port << ", pass = " << pass << std::endl;

    IRC_Serveur irc(port, pass);
    irc.run();

    return 0;
}
