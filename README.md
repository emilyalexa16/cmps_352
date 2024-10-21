### Purpose of This Project

This project is for students in CMPS 352, Fall 2024. The project contains files and directories for two purpose: assignment submissions and Ubuntu machines. Regarding assignment submissions, a set of directories are created for students to add source code file and other artifacts. The directories are named in the format of __asgn#__, where # is the assignment number. Two files (Dockerfile and compoose.yaml) are included for students to run Ubuntu machines as Docker containers on their own machines. 

### Assignment submissions

First, each student should find or create a directory which is the parent directory the project. let's assume it is name fall2024. Then, in the fall2024 directory, use the following command to git-clone the project that has created for each student. 

```
git clone  <URL>
````

You should see a directory named cs352 in fall2024. Change into the directory, you shoud find the following files and directories

```
   cs352
      |-> asgn1
         |-- README.md
      |-> asgn2
      |-- Dockerfile
      |-- compose.yaml
      |-- README.md
```

The asgn1 and asgn2 are directories for our programming assignment 1 and 2, respectively. 

### Running Ubuntu "Machines"

The double quotes surrounding the word machines are to show that it is not a real Ubuntu virtual machine. It is actually a Docker container, which gives a perception that it were a virtual machine. To start an Ubuntu, in the cs352 directory, enter the following in a Termial (on Mac) or PowerShell (on Windows) in the cs352 directory:

```
docker compose run --rm --name ubuntu server
```

You should see the prompt look like: `root@52c14702be4b:/usr/local/src#`.

You should see all the files/directories in the cs352 directoy of the host machine. You can change into the directory, e.g., `asgn1` for assignment 1, and use the text editor `vi` to create/edit your code. You can use the `gcc` C compiler to compile your C code and run the program. 

Once you are done with your work, you can enter `exit` to terminate the Ubuntu machine. 

