/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parsing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmafueni <jmafueni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 18:58:47 by jmafueni          #+#    #+#             */
/*   Updated: 2026/02/27 16:58:59 by jmafueni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Parsing.hpp"

void parse(const std::string& line, ParsedCommand& parse)
{
	std::stringstream	ss;
	std::string			token;
	std::string			str = line;

	parse.command.clear();
	parse.params.clear();
	parse.trailing.clear();
	parse.ban = false;

	size_t pos = str.find(" :");
	if (pos != std::string::npos)
	{
		parse.trailing = str.substr(pos + 2);
		str = str.substr(0, pos);
	}

	ss.str(str);
	while (ss >> token)
	{
		if (parse.command.empty())
			parse.command = token;
		else
			parse.params.push_back(token);
	}
	parse.params.push_back(parse.trailing);
	
}


void botfilterMessage(ParsedCommand& parse, std::string& message, const std::string& filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: Could not open file " << filename << std::endl;
		return;
	}
	
	std::string banned;
	while (std::getline(file, banned))
	{
		if (banned.empty())
			continue;
		
		size_t pos = 0;
		while ((pos = message.find(banned, pos)) != std::string::npos)
		{
			if ((pos == 0 || message[pos - 1] == (' ')) && (pos + banned.size() >= message.size() || message[pos + banned.size()] == ' '))
			{
				std::string mask(banned.size(), '*');
				message.replace(pos, banned.size(), mask);
				pos += mask.size();

				parse.ban = true;
				std::cout << "WARNING: be polite please, respect the channel rules" << std::endl;
			}
			else
				pos++;
		}
	}
}
