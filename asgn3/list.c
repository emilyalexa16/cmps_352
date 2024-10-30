/* Program:     Message list in C
   File name:   list.c
   Description: the program shows how to implement a message list
                with only append function. 
   Note:        1. Spaces allocated for the list and messages are 
                   NOT freed in this sample program. 
                2. newline is not removed from getline() use input
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "list.h"


// initialize the msgList
void init(List *msgList) {
   msgList->first = NULL;
   msgList->last = NULL;
   msgList->count = 0;
}

void append(List *msgList, Message *message) {
   if (msgList->first == NULL) {
      msgList->first = message;
      msgList->last = message;
   }
   else {
      msgList->last->next = message;
      msgList->last = message;
   }
   msgList->count++;
}

Message *createMessage(char* msgString) {
   Message *msg = (Message *) malloc(sizeof(Message));
   msg->message = msgString;
   msg->next = NULL;

   return msg;
}

void printList(List *msgList) {
   Message *ptr = msgList->first;
   for (int i = 0; i < msgList->count; i++) {
      printf("Message #%d - %s\n", i, ptr->message);
      ptr = ptr->next;
   }
}

void freeList(List *msgList) {
   Message *current = msgList->first;
   Message *next;
   for (int i = 0; i < msgList->count; i++) {
      next = current->next;
      free(current->message);
      free(current);
      current = next;
   }
   free(msgList);
}
