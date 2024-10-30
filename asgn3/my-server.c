/*
** A simple Server
   This program runs together with client.c as one system.

   To demo the whole system, you must:
   1. compile the server program:
        gcc -o server server.c server-helper.c
   2. run the program on freebsd1: 
         ./server HOST 41000 
            HOST: the domain name or IP of the server host
         e.g., ./server 172.30.129.135 41000
   3. compile the client program:
        gcc -o client client.c client-helper.c
   4. run the client on HOST: 
         ./client HOST 41000 myweb.html
         e.g., ./client 172.30.129.135 41000 client-helper.h

        HOST: the domain name or IP of the server host
        PORT: the socket port of the server.
        myweb.html: any ASCII file in the same directory
        make sure the server has been started before this.

   FOR STUDENTS:
     If you want to try this demo, you MUST use the port # assigned
     to you by your instructor. Since each http port can be associated
     to only one process (or one server), if another student tries to
     run the server with the default port, it will be rejected.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <netdb.h>
#include <pthread.h>
#include "server-helper.h"
#include "list.h"

#define BACKLOG 10
#define BUFFER_SIZE 256
#define MESSAGE_TYPE 2
#define EXIT_TYPE 99
#define ACK_TYPE 200

void start_subserver(int reply_sock_fd);
void *subserver(void * reply_sock_fd_as_ptr);
void handle_message(int reply_sock_fd, List *msgList);
void handle_exit(int reply_sock_fd, List *msgList);

int main(int argc, char *argv[]) {
   int sock_fd;
   int reply_sock_fd; 

   sock_fd = start_server(argv[1], argv[2], BACKLOG);

   if (sock_fd ==-1) {
      printf("start server error\n");
      exit(1);
   }

   while(1) {
      if ((reply_sock_fd = accept_client(sock_fd)) == -1) {
         continue;
      }
      start_subserver(reply_sock_fd);
   }
} 

void start_subserver(int reply_sock_fd) {
   int data_type = 0;
   int nReceived = 1;

   List *msgList = (List *)malloc(sizeof(List));
   init(msgList);

   recv(reply_sock_fd, &data_type, sizeof(int), 0);
   while (data_type > 0 && nReceived != 0) {
      if (data_type == MESSAGE_TYPE) {
         handle_message(reply_sock_fd, msgList);
         int *ack;
         ack[0] = ACK_TYPE;
         send(reply_sock_fd, ack, sizeof(ack), 0);
      } else if (data_type == EXIT_TYPE) {
         handle_exit(reply_sock_fd, msgList);
         freeList(msgList);
         break;
      } else {
         printf("Client sent invalid type\n");
      }
      nReceived = recv(reply_sock_fd, &data_type, sizeof(int), 0);
   }
}

void handle_message(int reply_sock_fd, List *msgList) {
   int nExpected = 0;
   int nReceived = 0;
   char buffer[BUFFER_SIZE];
   nReceived = recv(reply_sock_fd, &nExpected, sizeof(int), 0);
   nReceived = recv(reply_sock_fd, buffer, nExpected, 0);
   printf("Client sent: %s\n", buffer);
   Message *message = createMessage(strdup(buffer));
   append(msgList, message);
}

void handle_exit(int reply_sock_fd, List *msgList) {
   printList(msgList);
   close(reply_sock_fd);
   printf("Client closed the connection\n");
}

