/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 09:04:53 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/04 09:24:42 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
// ./webserv [configuration file]


int main()
{
	// 1. Create socket
	int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket == -1)
	{
		std::cerr << "Socket creation failed" << std::endl;
		return 1;
	}

	// 2. Configure server address
	sockaddr_in serverAddress;
	std::memset(&serverAddress, 0, sizeof(serverAddress));

	serverAddress.sin_family = AF_INET;
	serverAddress.sin_addr.s_addr = INADDR_ANY;
	serverAddress.sin_port = htons(8080);

	// 3. Bind socket to port
	if (bind(serverSocket, (struct sockaddr *)&serverAddress,
		sizeof(serverAddress)) == -1)
	{
		std::cerr << "Bind failed" << std::endl;
		close(serverSocket);
		return 1;
	}

	// 4. Start listening
	if (listen(serverSocket, 5) == -1)
	{
		std::cerr << "Listen failed" << std::endl;
		close(serverSocket);
		return 1;
	}

	std::cout << "Server is listening on port 8080..."
		<< std::endl;

	// 5. Accept client connection
	sockaddr_in clientAddress;
	socklen_t clientSize = sizeof(clientAddress);

	int clientSocket = accept(serverSocket,
	(struct sockaddr *)&clientAddress,
	&clientSize);

	if (clientSocket == -1)
	{
		std::cerr << "Accept failed" << std::endl;
		close(serverSocket);
		return 1;
	}

	std::cout << "Client connected!" << std::endl;

	// 6. Receive message
	char buffer[1024];
	std::memset(buffer, 0, sizeof(buffer));

	ssize_t bytesReceived = recv(clientSocket,
		buffer, sizeof(buffer) - 1, 0);

	if (bytesReceived > 0)
	{
		std::cout << "Received: " << buffer << std::endl;

		// 7. Send response
		const char *response = "Hello from Webserv!";

		send(clientSocket, response,
		std::strlen(response), 0);
	}

	// 8. Close sockets
	close(clientSocket);
	close(serverSocket);

	return 0;
}