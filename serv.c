#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <sys/types.h> 
#include <signal.h>
#include <unistd.h>
#include "list.h"

int servSockD = -1;
int clientSocket = -1;
list_t *mylist = NULL;

void sigint_handler(int sig) {
    (void)sig;  // unused parameter, just to avoid warnings

    printf("\n[SERVER] Caught Ctrl-C, shutting down gracefully...\n");

    // Free the linked list if it exists
    if (mylist != NULL) {
        list_free(mylist);
        mylist = NULL;
    }

    // Close client socket if open
    if (clientSocket >= 0) {
        close(clientSocket);
        clientSocket = -1;
    }

    // Close server socket if open
    if (servSockD >= 0) {
        close(servSockD);
        servSockD = -1;
    }

    // Exit the program
    exit(0);
}

#define PORT 9001
#define ACK "ACK"
  
int main(int argc, char const* argv[]) 
{ 
  
	  int n, val, idx;
    signal(SIGINT, sigint_handler);
    // create server socket similar to what was done in 
    // client program 
    servSockD = socket(AF_INET, SOCK_STREAM, 0); 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  
	  // list
		list_t *mylist;


    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list

    while(1){
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
				buf[n] = '\0';

        if(n > 0){
            token = strtok(buf, " ");
    
						if(strcmp(token,"exit") == 0){
							  list_free(mylist);
							  exit(1);
						}
						else if(strcmp(token,"get_length") == 0){
								// Make a Call
								val = list_length(mylist);
								sprintf(sbuf,"%s%d", "Length = ", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
								val = atoi(token);
								// Make a Call
								sprintf(sbuf,"%s%d", ACK, val);
								list_add_to_front(mylist,val);
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " ");
								idx = atoi(token);
								// Make a Call
								val = list_remove_at_index(mylist,idx);
								sprintf(sbuf,"%s%d", ACK, val);
						}
						else if(strcmp(token,"print") == 0){
							  sprintf(sbuf,"%s", listToString(mylist));
						}
						// ADD THE OTHER OPERATIONS
            else if(strcmp(token,"add_back") == 0){
              token = strtok(NULL, " ");  // value
              val = atoi(token);
              list_add_to_back(mylist, val);
              sprintf(sbuf, "%s%d", ACK, val);
            }
            else if(strcmp(token,"add_position") == 0){
              // add_position <index> <value>
              token = strtok(NULL, " ");  // index
              idx = atoi(token);
              token = strtok(NULL, " ");  // value
              val = atoi(token);
              list_add_at_index(mylist, idx, val);
              sprintf(sbuf, "%s%d", ACK, val);
            }
            else if(strcmp(token,"remove_back") == 0){
              val = list_remove_from_back(mylist);
              sprintf(sbuf, "%s%d", ACK, val);
            }
            else if(strcmp(token,"remove_front") == 0){
              val = list_remove_from_front(mylist);
              sprintf(sbuf, "%s%d", ACK, val);
            }
            else if(strcmp(token,"get") == 0){
              // get <index>
              token = strtok(NULL, " ");  // index
              idx = atoi(token);
              val = list_get_elem_at(mylist, idx);
              sprintf(sbuf, "%s%d", ACK, val);
            }


                // send's messages to client socket 
            send(clientSocket, sbuf, sizeof(sbuf), 0);
        }
				memset(buf, '\0', 1024);
    }
  
    return 0; 
}
