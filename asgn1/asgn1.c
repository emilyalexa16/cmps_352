#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char ** parse (char * string);
void print(char **tokenList);
void freeList(char **tokenList);

int main() {
	char *str;
	size_t strsize = 0;

	printf("Write something: ");
	getline(&str, &strsize, stdin);

	char **tokenList;
	tokenList = parse(str);

	print(tokenList);

	freeList(tokenList);

	return 0;
}

char ** parse (char * string) {
	char **tokenList; 
	size_t len = strlen(string);
	tokenList = malloc(len * sizeof(char*));
	char *token;
       	token = strtok(string, " \t\n");
	int i = 0;
	if (token == NULL || strcmp(token, "") == 0) {
		tokenList[i] = NULL;
	} else {
		while(token != NULL) {
			tokenList[i] = token;
			token = strtok(NULL, " \t\n");
			i++;
		}
	}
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
	free(tokenList);	
}
