#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// define the struct of nodes
struct MESSAGE {
   char *message;
   struct MESSAGE *next;
};
// give "struct MESSAGE" a short name (Message)
typedef struct MESSAGE  Message;

// define a struct and give it a short name
typedef struct LIST {
   Message *first;
   Message *last;
   int count;
} List; 

void init(List *msgList);
void append(List *msgList, Message *message);
Message *createMessage(char* msgString);
void printList(List *msgList);
void freeList(List *msgList);
