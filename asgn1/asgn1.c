#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char ** parse (char * string);
void print(char **tokenList);
void freeList(char **tokenList);

int main() {
	char *str = NULL;
	size_t strsize = 0;

	printf("Write something: ");
	getline(&str, &strsize, stdin);

	char **tokenList;
	tokenList = parse(str);

	print(tokenList);

	freeList(tokenList);
	free(str);

	return 0;
}

char ** parse (char * string) {
	char **tokenList;
	size_t listLen = 20;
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

void print(char **tokenList) {
	int i = 0;
	while (tokenList[i] != NULL) {	
		i++;
	}
	printf("# of Tokens:%d\nTokens: \n", i); 

	i = 0;
	while (tokenList[i] != NULL) {	
		printf("%s\n", tokenList[i]);
		i++;
	}
}

void freeList(char **tokenList) {
	int i = 0;
	while (tokenList[i] != NULL) {
		free(tokenList[i]);
		i++;
	}
	free(tokenList);
}

