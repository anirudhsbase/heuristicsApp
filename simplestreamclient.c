/**/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define BACKLOG 20
#define PORT "7777"
#define MAXBYTES 100

int main(int argc, char *argv[]){

	if(argc != 2){
		fprintf(stderr,"Usage: ./file www.example.com\n");
		exit(1);
	}

	int rv; // Return Value

	struct addrinfo hints, *res;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	if( (rv = getaddrinfo(argv[1], PORT, &hints, &res)) != 0 ){
		fprintf(stderr,"ERROR: %s\n",gai_strerror(rv));
		exit(1);
	}
	
	int sockfd;
	sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
	if(sockfd==-1){
		perror("socket");
		exit(1);

	}

	int yes=1;
	if( (rv=setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes))) == -1){
		perror("setsockopt");
		exit(1);
	}

	if( connect(sockfd, res->ai_addr, res->ai_addrlen) == -1){
		perror("connect");
		exit(1);
	}

	void *mainip;
	char ip[INET6_ADDRSTRLEN];
	if(res->ai_family == AF_INET){
		mainip = &((struct sockaddr_in *)res->ai_addr)->sin_addr;
	}
	else{
		mainip = &((struct sockaddr_in6 *)res->ai_addr)->sin6_addr;
	}
	inet_ntop(res->ai_family, mainip, ip, INET6_ADDRSTRLEN);	
	printf("Connecting...\n");

	freeaddrinfo(res);

	char bytes[MAXBYTES];
	int numbytes;
	if( (numbytes = recv(sockfd, (void *)bytes, MAXBYTES, 0)) == -1 ){
		perror("recv");
		exit(1);
	}
	bytes[numbytes]='\0';
	printf("\n====\n%s\n====\n",bytes);

	close(sockfd);
	return 0;
}
