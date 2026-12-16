/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obutolin <obutolin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 09:04:53 by obutolin          #+#    #+#             */
/*   Updated: 2026/11/23 17:18:33 by obutolin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

#include "ServerSocket.hpp"
// ./webserv [configuration file]


int main()
{
	ServerSocket serverSocket(8080);
	// 5. Accept client connection
	while (true)
	{
		std::cout << "Waiting for client..." << std::endl;
		sockaddr_in clientAddress;
		socklen_t clientSize = sizeof(clientAddress);
		int clientSocket = accept(serverSocket.getFd(),
			(struct sockaddr *)&clientAddress,
			&clientSize);
		if (clientSocket == -1)
		{
			// The accept() function was interrupted by a signal
			// that was caught before a valid connection arrived.
			if (errno == EINTR)
                continue;
            std::cerr << "Accept failed" << std::endl;
            continue;
		}
		std::cout << "Client connected!" << std::endl;

		// 6. Receive message
		const int buffer_len = 1024;
		char buffer[buffer_len];
		while (true)
		{
			for (int i = 0; i < buffer_len; ++i)
		        buffer[i] = 0;

			ssize_t bytesReceived = recv(clientSocket,
				buffer, sizeof(buffer) - 1, 0);

			if (bytesReceived == 0)
			{
				std::cout << "Client disconnected" << std::endl;
                break;
			}
			if (bytesReceived == -1)
            {
                std::cerr << "Recv failed" << std::endl;
                break;
            }
			std::cout << "Received: " << buffer << std::endl;

			// 7. Send response
			std::cout.write(buffer, bytesReceived);
            std::cout << std::endl;

			const char *response = "Message received!\n";
            size_t totalSent = 0;
            size_t responseSize = std::strlen(response);

            while (totalSent < responseSize)
            {
                ssize_t sent = send(
                    clientSocket,
                    response + totalSent,
                    responseSize - totalSent,
                    0
                );

                if (sent <= 0)
                    break;

                totalSent += static_cast<size_t>(sent);
            }

            if (totalSent < responseSize)
                break;
		}

		// 8. Close sockets
		close(clientSocket);
	}
	// close(serverSocket);

	return 0;
}