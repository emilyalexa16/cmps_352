# A Client-Server Dev Environment and a Client-Server Sample App

This project may be used to set up a development for client-service applications using Linux Operating System and the project shows a simple client-server application using sockets in the C programming language. The server listens to TCP connections at a socket and then serves either requests for local text files or accepts a message from the client. The server may only terminate when the user enters CTRL + C. 

## Start an Ubuntu machine as server and Ubuntu machines as clients. 

### To start a Ubuntu machine to run the server

```
docker compose run --rm --name server server
```

### To start Ubuntu machines to run the client 

```
docker compose run --rm --name client1 client
```

Each client requires to use a different container name, i.e., change client1 to client2, client3, etc. 

### Compile the server and the client programs

The sample application is in _client-server_ directory. You may compile the programs on either the Ubuntu server machine or a client machine. 

```
cd client-server
gcc -o server server.c server-helper.c
gcc -o client client.c client-helper.c
```

### Start the application server

In the _client-server_ directory on the Ubuntu server machine, enter:

```
./server server 41000
```

You may use any non-privileged port for the applciation server to listen to.

### Start an application client

In the _client-server_ directory on an Ubunto client machine, enter
```
./client server 41000 client-helper.h
```

_server_: container name of the Ubuntu server. The name is defined in compose.yaml.

_41000_: port the application server listens to. 

_client-helper.h_: a file in the current directory. It can be any file in the directory

## Running the Remote Server at AWS

### Download AWS VPN Client and Configuration. 

Click the following link to download, install, configure the app. 

https://scranton.edu/apps/aws

### Connect to the AWS VPN

Run the AWS VPN client and connect to the VPN 

### Test your connect by ogging into the remote machine (a FreeBSD machine)

```
ssh yourfirstname-yourlastname@172.30.129.135
exit
```
### Secure-copying files to the remote machine

```
scp client-server/server* yourfirstname-yourlastname@172.30.129.135:/usr/home/yourfirstname-yourlastname/.
```
### Compiling and starting the app server on the remote machine

```
ssh yourfirstname-yourlastname@172.30.129.135
cd client-server
gcc -o server server.c server-helper.c
./server 172.30.129.135 41000
```

### Run the app client on a local Ubuntu 

Start another Terminal/PowerShell on your local machine, enter:

```
docker compose run --rm --name remoteclient1 remoteclient
cd client-server
make
./client 172.30.129.135 41000 client-helper.h
```
### exit from the remote machine

Kill the app server by pressing CTRL + c

```
exit
```

### Disconnect the VPN

Your VPN connection incurs cost to the University. so please DISCONNECT the VPN once it is no longer needed. 

