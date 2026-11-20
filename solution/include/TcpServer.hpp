/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TcpServer.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:02:13 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/18 10:50:24 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef TCPSERVER_HPP
#define TCPSERVER_HPP

#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

class TcpServer
{
	private:
		const int	_port;
		int			_serverSocket;
		int			_serverSocketOptionValue;
		sockaddr_in	_serverAddress;
		int			_maxConnections;
		// TcpServer(void);
		// TcpServer(TcpServer const& other);
		// TcpServer &operator= (TcpServer const &other);

	protected:
		void		setServerSocketOptions(void);
		void		configureServerAddress(void);
		void		listenServerSocket(void) const;

	public:
		TcpServer(int port);
		~TcpServer(void);
		int			getServerSocket(void) const;

		class SocketException: public std::exception
		{
			public:
				const char *what() const throw();
		};
};

#endif