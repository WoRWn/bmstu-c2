#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "defines.h"
#include "enigma.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define ROTOR_PORT 8081
#define NETWORK_ADDRESS "172.20.10.6"

static exit_t connect_to_server(int *net_socket);

int main(void)
{
    exit_t exit_code = OK;
    int network_socket = -1;
    if ((exit_code = connect_to_server(&network_socket)) == OK)
        exit_code = process_enigma(network_socket);
    if (network_socket != -1)
	    close(network_socket);
	return exit_code;
}

static exit_t connect_to_server(int *net_socket)
{
    exit_t exit_code = OK;
    int network_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_address = {0};
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(ROTOR_PORT);
	server_address.sin_addr.s_addr = inet_addr(NETWORK_ADDRESS);

	int connection_status = connect(network_socket, (struct sockaddr *) &server_address, sizeof(server_address));
	if (connection_status == -1)
    {
		printf("Ошибка подключения к серверу.\n");
        exit_code = CONNECTION_ERR;
	}
    else
        *net_socket = network_socket;
    return exit_code;
}
