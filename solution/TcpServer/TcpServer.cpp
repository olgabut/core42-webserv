/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TcpServer.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:02:16 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/18 10:50:52 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "TcpServer.hpp"


const char *TcpServer::SocketException::what() const throw()
{
	return "Exception from bureaucrat: Grade is too high!";
}
void	TcpServer::setServerSocketOptions(void)
{
	if (_serverSocket != -1)
	{
		// Allow reuse of local address
		if (setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR,
			&_serverSocketOptionValue,
			sizeof(_serverSocketOptionValue)) == -1)
			throw SocketException(); // Setsockopt failed
	}
}

void	TcpServer::configureServerAddress(void)
{
	_serverAddress.sin_family = AF_INET;
	_serverAddress.sin_addr.s_addr = INADDR_ANY;
	_serverAddress.sin_port = htons(_port);
	for (int i = 0; i < 8; i++)
        _serverAddress.sin_zero[i] = 0;
}

void	TcpServer::listenServerSocket(void) const
{
	if (_serverSocket == -1
		|| _maxConnections == 0
		|| listen(_serverSocket, _maxConnections) == -1)
		throw SocketException(); // Listen failed
	std::cout << "Server is listening on port 8080..." << std::endl;
}

TcpServer::TcpServer(int port)
: _port(port),
  _serverSocket(-1),
  _serverSocketOptionValue(1),
  _maxConnections(5)
{
	// Create server socket
	_serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverSocket == -1)
		throw SocketException(); // Socket creation failed

	setServerSocketOptions();
	configureServerAddress();
	// Bind server socket to port
	if (bind(_serverSocket, (struct sockaddr *)&_serverAddress,
		sizeof(_serverAddress)) == -1)
		throw SocketException(); // Bind failed
	// Start listening
	listenServerSocket();
}

TcpServer::~TcpServer(void)
{
	if (_serverSocket != -1)
		close(_serverSocket);
}

int	TcpServer::getServerSocket(void) const
{
	return (_serverSocket);
}
