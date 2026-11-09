

## SOCKET and CLOSE functions
Sockets act as the contact points for network data exchange, it's like endpoints for sending and receiving data across a network.
Types of sockets:
- Stream Sockets (TCP)
- Datagram Sockets (UDP)

### Syntex
```C++
#include <sys/socket.h>
int sockfd = socket(int domain, int type, int protocol);

// Return sockfd - a socket file descriptor in a communications domain (a non-negative integer)
//      or return (-1) and errno set.
// domain - the address family used in the communications domain
//      !domain = AF_INET : IPv4 addresses
//      domain = AF_INET6 : IPv6 addresses
//      domain = AF_UNIX : UNIX domain sockets
//      domain = AF_UNSPEC : Unspecified
// type - the socket type
//      !type = SOCK_STREAM : TCP socket (Byte stream, no message boundaries)
//      type = SOCK_DGRAM : UDP socket (Individual messages, but with no guarantee of order or delivery)
//      type = SOCK_SEQPACKET: Individual messages; preserves the order and boundaries of the messages
// protocol
//      !protocol = 0 : to use an unspecified default protocol appropriate for the requested socket type
//      protocol = <non-zero> : a particular protocol to be used with the socket

// Example
int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

```

```C++
#include <unistd.h>
int close(int fildes);

// Example
close(sockfd);
```

## HTONS and NTOHS functions

HtoNS - Converts multi-byte integer types from **Host** byte order to **Network Byte Order** (**Short**)
NtoHS - Converts multi-byte integer types from **Network Byte Order** byte order to **Host** (**Short**)

* Host Byte Order — the byte order used by the local system.
* Network Byte Order — the byte order used on the network (Big Endian).

```C++
#include <netinet/in.h>
uint16_t htons(uint16_t hostshort);
uint16_t ntohs(uint16_t netshort);

// Example
htons(8080);
```

## struct sockaddr_in - Structures for handling IPv4 addresses and port

Use in bind and accept functions

```C++
#include <netinet/in.h>

struct sockaddr_in {
    sa_family_t      sin_family;   // e.g. AF_INET (unsigned integer)
    in_port_t        sin_port;     // e.g. htons(3490)
    struct in_addr   sin_addr;     // IPv4 address, see struct in_addr, below
    char             sin_zero[8];  // zero this if you want to
};

struct in_addr {
    in_addr_t        s_addr;  // load with inet_aton()
};
typedef uint32_t in_addr_t; // unsigned short (32 bits)
typedef uint16_t in_port_t; // unsigned long (16 bits)

// Example
sockaddr_in serverAddress = {0};
serverAddress.sin_family = AF_INET;
serverAddress.sin_addr.s_addr = INADDR_ANY;
serverAddress.sin_port = htons(8080);
```


## BIND function

Bind a socket, with a specific local address and port number which allows the socket to listen for incoming connection on that address.

### Syntex
```C++
#include <sys/socket.h>

int bind(int socket, const struct sockaddr *address, socklen_t address_len);

// Return 0 - ok
//		or return (-1) and errno set
// socket - file descriptor - see SOCKET function, higher
// *address - Points to a sockaddr structure containing the address to be bound to the socket.
//      see struct sockaddr_in, below
// address_len - specifies the size of the address structure to inform the system how much data to expect
//      address_len = sizeof(address)

// Example
bind(sockfd, (struct sockaddr*)&address, sizeof(address));
```

## LISTEN function

Listens for socket connections and limit the queue of incoming connections

```C++
#include <sys/socket.h>

int listen(int socket, int backlog);

// Return 0 - OK
//      or return (-1) and errno set.
// socket - socket connections - see SOCKET function, higher
// backlog - specifies the maximum number of pending connections
//           that can be queued while the server is busy

// Example
listen(serverSocket, 5);
```

## ACCEPT function
Accepts a new connection on a socket

```C++
#include <sys/socket.h>
int accept(int socket, struct sockaddr *restrict address, socklen_t *restrict address_len);

// Return non-negative file descriptor of the accepted socket
//      or return (-1) and errno set.
// socket - server socket, that was created with socket(), has been bound to an address with bind(),
//          and has issued a successful call to listen().
// sockaddr - Either a null pointer, or a pointer to a sockaddr structure
//          where the address of the connecting socket shall be returned.
// address_len - specifies the size of the address structure to inform the system how much data to expect
//      address_len = sizeof(address)

// Example
int clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddress, &clientSize);
close(clientAddress);
```

## RECV function

Receive a message from a connected socket

```C++
#include <sys/socket.h>
ssize_t recv(int socket, void *buffer, size_t length, int flags);

// Return length of the message in bytes
//      0 - if no messages are available to be received and the peer has performed an orderly shutdown
//      (-1) and errno set.
// socket - client socket file secriptor
// *buffer - Points to a buffer where the message should be stored
// length - length in bytes of the buffer pointed to by the buffer argument
// flags - type of message reception
//      !flags = 0 : no specific flags
//      flags = MSG_PEEK — read data without removing it from the input buffer
//      flags = MSG_WAITALL — wait until the requested number of bytes has been received (if possible)
//      flags = MSG_DONTWAIT — enable non-blocking mode for the call

// Example
int buffer_len = 1024;
char buffer[buffer_len];
for (int i = 0; i < buffer_len; ++i)
        buffer[i] = 0;
ssize_t bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
```

## SEND function
Send a message on a socket

```C++
#include <sys/socket.h>
ssize_t send(int socket, const void *buffer, size_t length, int flags);

// Return Successful completion of a call to send() does not guarantee delivery of the message
//      (-1) and errno set - indicates only locally-detected errors.
// socket - client socket file description
// *buffer - Points to the buffer containing the message to send
// length - Specifies the length of the message in bytes
// flags - type of message transmission
//      !flags = 0 : no specific flags
//      flags = MSG_EOR : Terminates a record (if supported by the protocol)
//      flags = MSG_OOB : Sends out-of-band data on sockets that support out-of-band communications.

// Example
const char *response = "Hello from Webserv!";
send(clientSocket, response, std::strlen(response), 0);
```


execve, pipe, strerror, gai_strerror, errno, dup,
dup2, fork, socketpair,
select, poll, epoll (epoll_create, epoll_ctl,
epoll_wait), kqueue (kqueue, kevent),
chdir, bind, connect,
getaddrinfo, freeaddrinfo, setsockopt, getsockname,
getprotobyname, fcntl, read, write, waitpid,
kill, signal, access, stat, open, opendir, readdir
and closedir.