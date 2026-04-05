
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "server.h"

typedef struct Node {
  char *name;
  char *passwd;
  int auth;
} Node;

void processdata(sconn *sc){
  Node *node = (Node *)sc->sconn_data;
  if(node->auth == 1){
    strcpy(sc->outbuf, sc->inbuf);
    server_write(sc);
  }
  else if(node->auth == 0){
    if(!strncmp(sc->inbuf, "Password1234", 12)){
      node->auth = 1;
      strcpy(sc->outbuf, "Authentication complete\n");
      server_write(sc);
    }
    else{
      strcpy(sc->outbuf, "Wrong password\n");
      server_write(sc);
      node->auth = 0;
    }
  }

  return;
}

void newconn(sconn *sc){
  Node *new = (Node *)malloc(sizeof(Node));
  new->auth = 0;
  sc->sconn_data = (void *)new;
  memcpy(sc->outbuf, "Input password\n> ", 17);
  return;
}

void removeconn(sconn *sc){
  strcpy(sc->outbuf, "Closing the connection\n");
  return;
}

int main(){
  signal(SIGPIPE, SIG_IGN);
  signal(SIGINT, signalHandler);
  signal(SIGTERM, signalHandler);

  init(NULL, "7777", 20, &processdata, &newconn, &removeconn);
  int rv = loop();

  return rv;
}
