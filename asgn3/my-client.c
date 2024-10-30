/*
** a simple web browser
** compile: gcc -o client client.c client-helper.c
** run: client HOST PORT myweb.html
**    e.g., ./client 172.30.129.135 41000 client-helper.h
**
** HOST: the domain name or IP of the server host 
** PORT: the socket port of the server. 
** myweb.html: any ASCII file in the same directory
** make sure the server has been started before this.
**
** Basic steps for client to communicate with a servr
** 1: get a socket
** 2: connect to the server using ip and port
** 3: read and/or write as many times as needed
** 4: close the socket.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "client-helper.h"

#define BUFFER_SIZE 256 
#define MESSAGE_TYPE 2
#define EXIT_TYPE 99

void sendPacket(int server_socket, int type, char *message);

int main(int argc, char *argv[]) {
   int server_socket = get_server_connection(argv[1], argv[2]);

   while (1) {
      char *message = NULL;
      size_t msg_size = BUFFER_SIZE;
      printf("Write your message then press ENTER: ");
      getline(&message, &msg_size, stdin);
      message[strcspn(message, "\n")] = '\0';
      if (strcmp(message, "####") == 0) {
         sendPacket(server_socket, EXIT_TYPE, message);
         break;
      } else {
         sendPacket(server_socket, MESSAGE_TYPE, message);
         int *ack;
         recv(server_socket, ack, sizeof(ack), 0);
      }
   }
   close(server_socket);
}
 
void sendPacket(int server_socket, int type, char *message) {
   int nBytes = strlen(message) + 1;
   send(server_socket, &type, sizeof(int), 0);
   send(server_socket, &nBytes, sizeof(int), 0);
   send(server_socket, message, nBytes, 0);
}
