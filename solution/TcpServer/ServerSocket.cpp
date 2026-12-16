/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerSocket.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 16:02:16 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/20 11:48:45 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ServerSocket.hpp"

// class ServerSocket
// {
// 	private:
// 		const int	_port;
// 		int			_fd;
// 		int			_OptionValue;
// 		sockaddr_in	_serverAddress;
// 		int			_maxConnections;
// 		// ServerSocket(void);
// 		// ServerSocket(ServerSocket const& other);
// 		// ServerSocket &operator= (ServerSocket const &other);

// 	protected:
// 		void		setServerSocketOptions(void);
// 		void		configureServerAddress(void);
// 		void		listenServerSocket(void) const;

// 	public:
// 		ServerSocket(int port);
// 		~ServerSocket(void);

// 		void create();
// 		void bindSocket();
// 		void listenSocket(int backlog);

// 		int acceptClient();
// 		int			getFd(void) const;

// 		class SocketException: public std::exception
// 		{
// 			public:
// 				const char *what() const throw();
// 		};
// };


const char *ServerSocket::SocketException::what() const throw()
{
	return "Exception from bureaucrat: Grade is too high!";
}

void	ServerSocket::setOptions(void)
{
	if (_fd != -1)
	{
		// Allow reuse of local address
		if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR,
			&_optionValue,
			sizeof(_optionValue)) == -1)
		{
			close(_fd);
			_fd = -1;
			throw std::runtime_error("Setsockopt failed");
		}
	}
}

void	ServerSocket::configureHints(void)
{
	for (size_t i = 0; i < sizeof(_hints); i++) {
		((unsigned char *)&_hints)[i] = 0;
	}
	_hints.ai_family = AF_UNSPEC; // Either IPv4 or IPv6
	_hints.ai_socktype = SOCK_STREAM;
	_hints.ai_protocol = IPPROTO_TCP;
	_hints.ai_flags = AI_PASSIVE;
}

void	ServerSocket::listenServerSocket(void) const
{
	if (_fd == -1
		|| _maxConnections == 0
		|| listen(_fd, _maxConnections) == -1)
		throw std::runtime_error("Listen failed");
	std::cout << "Server is listening on port " << _port << "..." << std::endl;
}

// Constructor
ServerSocket::ServerSocket(int port)
: _port(port),
  _fd(-1),
  _optionValue(1),
  _maxConnections(5)
{
	configureHints();
	int status = getaddrinfo(NULL, "8080", &_hints, &_res);
	if (status != 0) {
		throw std::runtime_error(gai_strerror(status));
	}
	// Create server socket
	_fd = socket(
		_res->ai_family,
		_res->ai_socktype,
		_res->ai_protocol);
	if (_fd == -1)
		throw std::runtime_error("Socket creation failed");

	if (_fd == -1
		|| bind(_fd, _res->ai_addr, _res->ai_addrlen) == -1)
	{
		throw std::runtime_error("Bind failed");
	}
	// Start listening
	listenServerSocket();
}

// Destructor
ServerSocket::~ServerSocket(void)
{
	if (_fd != -1)
	{
		close(_fd);
		_fd = -1;
	}
}

int	ServerSocket::getFd(void) const
{
	return (_fd);
}
