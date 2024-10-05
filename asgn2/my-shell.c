/* my-shell.c: My Simple Shell
* Compile: gcc -o my-shell my-shell.c
* Run: ./my-shell
* Description: This program simulates a shell in the UNIX operating system.
*/

#include <stdio.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>

bool commandsMatch(char * command1, char * command2); 
char ** parse (char * string);
void freeList(char **tokenList);

int main() {
    while(true) {
        printf("gotiangco: ");
	int status = 0;
    	char *input = NULL;
	size_t strsize = 0;
	getline(&input, &strsize, stdin);
	char **tokenList;
        tokenList = parse(input);	
	free(input);

	if (tokenList[0] != NULL) {
	    if ((commandsMatch(tokenList[0], "exit") || commandsMatch(tokenList[0], "quit")) && (tokenList[1] == NULL)) {
		freeList(tokenList);
		break;
	    }
	    else if (commandsMatch(tokenList[0], "cd") || commandsMatch(tokenList[0], "chdir")) {
		if (tokenList[1] == NULL) {
		    chdir("~");
		} else {
		    chdir(tokenList[1]);
		}
		freeList(tokenList);
	    } 
	    else {
		int cpid = fork();
		if (cpid == 0) {
		    execvp(tokenList[0], tokenList);
		    printf("gotiangco: command unknown. try again.\n");
		    exit(1);    
		}
		else {
		    waitpid(cpid, &status, 0); 
		    free(tokenList);
		}	
	    }
	}
    }
    return 0;
}

bool commandsMatch(char * command1, char * command2) {
    if (strcmp(command1, command2) == 0) { return true; }
    else { return false; }
}

char ** parse (char * string) {
	char **tokenList;
	size_t listLen = strlen(string);
	tokenList = malloc(listLen * sizeof(char*));

       	char *token = strtok(string, " \t\n");

	int i = 0;
	while(token != NULL) {	
		tokenList[i]  = malloc(strlen(token) * sizeof(char));
		strcpy(tokenList[i], token);
		token = strtok(NULL, " \t\n");
		i++;
	}
	tokenList[i] = NULL;
	return tokenList;
}

void freeList(char **tokenList) {
	int i = 0;
	while (tokenList[i] != NULL) {
		free(tokenList[i]);
		i++;
	}
	free(tokenList);
}

