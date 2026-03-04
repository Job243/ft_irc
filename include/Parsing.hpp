/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parsing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmafueni <jmafueni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 17:37:39 by jmafueni          #+#    #+#             */
/*   Updated: 2026/02/27 17:02:50 by jmafueni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <iostream>
# include <string>
# include <vector>
# include <cstring>
# include <fstream>
# include <sstream>
# include <netinet/in.h>
# include <sys/socket.h>
# include <arpa/inet.h>
# include <unistd.h>
# include <map>
# include <poll.h>
# include "IRC_Serveur.hpp"
# include "Chanel.hpp"
# include "Client.hpp"
# include "bot.hpp"

struct ParsedCommand
{
		std::string					ban_word;	
		std::string                 command;
		std::string                 trailing;
		std::vector<std::string>    params;
		bool						ban;
};

void	parse(const std::string& line, ParsedCommand& parse);
void	botfilterMessage(ParsedCommand& parse, std::string& message, const std::string& filename);
