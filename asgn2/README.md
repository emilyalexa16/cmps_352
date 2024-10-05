# My Simple Shell
This is my final submission of Assignment 2. 

## Completed Features
- Display a prompt
- Read a command line from standard input
- Start a process to execute the command and waits until the process completes
- Display another prompt and read another command line from standard input

## Semi-Complete Features
- The program can correctly handle all commands in the bin and usr/bin directories
*except* for "cd" and "chdir" when they have no parameters or one parameter, the "~"
symbol. The program is supposed to change the path to the home directory, but my
solution did not work for this specific case only.

## Incomplete Features
- Run a program in background
- Parallel commands

## C Functions
- The commandsMatch() method takes in two string parameters as input and outputs true if the strings
are the same, or false if the strings are different. It is used to check if the command that the user
entered is exit, quit, cd, or chdir.
- The parse() method takes in one string parameter as input and outputs the parsed string as a list of
strings. It is used to separate the commands that the user entered.
- The freeList() method takes in a list of strings as a parameter and has no output. It is used to free
the allocated memory used for the parsed input string.
