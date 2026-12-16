<details>
  <summary><b>GETADDINFO and FREEADDINFO</b></summary>
Translates a human-readable website name (like "google.com") and a port or service (like "http" or "80") into the exact IP addresses and network settings your program needs to connect or listen
  
```C++
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int getaddrinfo(const char *restrict node,
               const char *restrict service,
               const struct addrinfo *restrict hints,
               struct addrinfo **restrict res);

// Returns 0 if it succeeds
//      or 1 of the nonzero error codes
// node - domain name, IP-address or NULL
// service - port number (string) or service type (example "http")
// hints - filter (ai_family: AF_UNSPEC, AF_INET, AF_INET6; ai_socktype: SOCK_STREAM, SOCK_DGRAM; flags like AI_PASSIVE or AI_NUMERICHOST).
// res - pointer to stract addrinfo

void freeaddrinfo(struct addrinfo *res);


struct addrinfo {
    int              ai_flags;
    int              ai_family;
    int              ai_socktype;
    int              ai_protocol;
    socklen_t        ai_addrlen; //the value will be set by getaddinfo()
    struct sockaddr *ai_addr; //the value will be set by getaddinfo()
    char            *ai_canonname; //the value will be set by getaddinfo()
    struct addrinfo *ai_next; //the value will be set by getaddinfo()
};
```
</details>

<details>
  <summary><b>SOCKET and CLOSE functions</b></summary>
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
//      !type = SOCK_STREAM : TCP socket (Byte stream, no message boundaries) two-way connected communication streams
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
</details>

<details>
  <summary><b>HTONS and NTOHS functions</b></summary>

- HtoNS - Converts multi-byte integer types from **Host** byte order to **Network Byte Order** (**Short**)
- NtoHS - Converts multi-byte integer types from **Network Byte Order** byte order to **Host** (**Short**)

* Host Byte Order — the byte order used by the local system.
* Network Byte Order — the byte order used on the network (Big Endian).

```C++
#include <netinet/in.h>
uint16_t htons(uint16_t hostshort);
uint16_t ntohs(uint16_t netshort);

// Example
htons(8080);
```

</details>

<details>
  <summary><b>SETSOCKOPT function</b></summary>
Set the socket options

```C++
#include <sys/socket.h>
int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len);

// Return 0 - OK
//      or return (-1) and errno set.
// socket - file descriptor - see SOCKET function, higher
// level - the protocol level at which the option resides
//      !level = SOL_SOCKET : socket level
//      level = IPPROTO_TCP : TCP level
// option_name - option to set
//      ?option_name = SO_DEBUG : Turns on recording of debugging information. Takes int value (bool)
//      option_name = SO_BROADCAST : Permits sending of broadcast messages, if this is supported by the protocol. Takes int value (bool)
//      !option_name = SO_REUSEADDR : In validating addresses supplied to bind() should allow reuse of local addresses, if this is supported by the protocol. Takes int value (bool)
//      ?option_name = SO_KEEPALIVE : Keeps connections active by enabling the periodic transmission of messages, if this is supported by the protocol. Takes int value (bool). If the connected socket fails to respond to these messages, the connection is broken and threads writing to that socket are notified with a SIGPIPE signal.
//      option_name = SO_LINGER : the system shall block the calling thread during close()
//      option_name = SO_OOBINLINE : Leaves received out-of-band data (data marked urgent) inline
//      option_name = SO_SNDBUF : Sets send buffer size
//      option_name = SO_RCVBUF : Sets receive buffer size
//      option_name = SO_DONTROUTE : Requests that outgoing messages bypass the standard routing facilities
//      option_name = SO_RCVLOWAT : Sets the minimum number of bytes to process for socket input operations
//      option_name = SO_RCVTIMEO : Sets the timeout value that specifies the maximum amount of time an input function waits until it completes
//      option_name = SO_SNDLOWAT : Sets the minimum number of bytes to process for socket output operations
//      option_name = SO_SNDTIMEO : Sets the timeout value specifying the amount of time that an output function blocks because flow control prevents data from being sent
// *option_value - option value
// option_len - specifies the size of the option value

// Example
int opt = 1;
setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
```

</details>

<details>
  <summary><b>struct sockaddr_in - Structures for handling IPv4 addresses and port</b></summary>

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
</details>

<details>
  <summary><b>BIND function</b></summary>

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
</details>

<details>
  <summary><b>LISTEN function</b></summary>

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
</details>

<details>
  <summary><b>ACCEPT function</b></summary>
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
</details>

<details>
  <summary><b>RECV function</b></summary>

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
</details>

<details>
  <summary><b>SEND function</b></summary>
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
</details>

execve, pipe, strerror, gai_strerror, errno, dup,
dup2, fork, socketpair,
select, poll, epoll (epoll_create, epoll_ctl,
epoll_wait), kqueue (kqueue, kevent),
chdir, bind, connect,
getaddrinfo, freeaddrinfo, setsockopt, getsockname,
getprotobyname, fcntl, read, write, waitpid,
kill, signal, access, stat, open, opendir, readdir
and closedir.


Список служб на компе
```
> cat /etc/services
or
> less /etc/services
```
Порядок байт
> lscpu

sudo nvim /etc/hosts - файл с алиасами на IP-адреса
sudo tcpdump -i any port 53
sudo resolvectl flash-caches - чистим DNS кэш



структура http
https://datatracker.ietf.org/doc/html/rfc1945/

текущие соединения
lsof -iTCP:33333

утилита для работы с сетевыми соединениями (netcat)
nc 127.0.0.1 8080