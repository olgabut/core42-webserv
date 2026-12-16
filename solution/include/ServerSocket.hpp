/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerSocket.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:02:13 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/25 10:14:57 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef SERVERSOCKET_HPP
#define SERVERSOCKET_HPP

#include <iostream>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

class ServerSocket
{
	private:
		const int			_port;
		int					_fd;
		int					_optionValue;
		struct addrinfo		_hints;
		struct addrinfo		*_res;
		int					_maxConnections;
		// ServerSocket(void);
		// ServerSocket(TcpServer const& other);
		// ServerSocket &operator= (TcpServer const &other);

	protected:
		void		setOptions(void);
		void		configureHints(void);
		void		listenServerSocket(void) const;

	public:
		ServerSocket(int port);
		~ServerSocket(void);

		int			getFd(void) const;

		class SocketException: public std::exception
		{
			public:
				const char *what() const throw();
		};
};

#endif