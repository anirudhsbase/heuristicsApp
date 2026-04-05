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

void notmysighandler(int s){
	int saved_errno = errno;
	while(waitpid(-1, NULL, WNOHANG) > 0);
	errno = saved_errno;
}

int main(){

	int rv; // Return Value
	char welcome[] = "welcome welcome welcome\n";

	struct addrinfo hints, *res;
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	if( (rv = getaddrinfo(NULL, PORT, &hints, &res)) != 0 ){
		fprintf(stderr,"ERROR: %s\n",gai_strerror(rv));
		exit(1);
	}
	
	int sockfd;
	sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
	if(sockfd==-1){
		perror("socket");
		// fprintf(stderr,"ERROR: Socket setting failed\n");
		exit(1);

	}

	int yes=1;
	if( (rv=setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes))) == -1){
		perror("setsockopt");
		// fprintf(stderr,"ERROR: setsockopt failed %d\n",rv);
		exit(1);
	}

	if( bind(sockfd, res->ai_addr, res->ai_addrlen) == -1){
		perror("bind");
		// fprintf(stderr,"ERROR: Binding failed\n");
		exit(1);
	}

	freeaddrinfo(res);

	if( listen(sockfd, BACKLOG) == -1){
		perror("listen");
		// fprintf(stderr,"ERROR: Listening failed\n");
		exit(1);
	}

	struct sigaction sa;
	sa.sa_handler = notmysighandler;
	sa.sa_flags = SA_RESTART;
	sigemptyset(&sa.sa_mask);
	if(sigaction(SIGCHLD, &sa, NULL) == -1){
		perror("sigaction");
		exit(1);
	}

	printf("Setup Done\n");
	
	struct sockaddr_storage client;
	char ip[INET6_ADDRSTRLEN];
	int newfd;
	while(1){

		socklen_t clientaddrsize = sizeof(client);
		newfd = accept(sockfd, (struct sockaddr *)&client, &clientaddrsize);
		if(newfd == -1){
			perror("accept");
			exit(1);
		}
		
		void *mainip;
		if(client.ss_family == AF_INET){
			mainip = &((struct sockaddr_in *)&client)->sin_addr;
		}
		else{
			mainip = &((struct sockaddr_in6 *)&client)->sin6_addr;
		}
		inet_ntop(client.ss_family, mainip, ip, INET6_ADDRSTRLEN);
		printf("Got comms from %s\n",ip);

		if(!fork()){
			close(sockfd);
			if( send(newfd, welcome, strlen(welcome), 0) == -1){
				perror("send");
				exit(1);
			}
			close(newfd);
			exit(0);
		}
		close(newfd);
	}
	close(sockfd);

	return 0;
}
