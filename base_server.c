#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define LISTEN_BACKLOG 50
#define BUFFER_SIZE 500
#define handle_error(msg) \
	do { perror(msg); exit(EXIT_FAILURE); } while(0)



int main(void){
	int sfd, cfd;
	socklen_t peer_addr_size;
	struct sockaddr_in my_addr, peer_addr;
	char send_msg[BUFFER_SIZE] = "Hello!!";
	char recv_msg[BUFFER_SIZE];
	
	memset(recv_msg, 0, BUFFER_SIZE);
	printf("Server starting...\n");
	sfd =socket(AF_INET, SOCK_STREAM, 0);
	if(sfd == -1)
		handle_error("socket");
	printf("Socket created...\n");

	memset(&my_addr, 0, sizeof(my_addr));
	inet_pton(AF_INET, "127.0.0.1", &my_addr.sin_addr.s_addr);
	my_addr.sin_family = AF_INET;
	my_addr.sin_port = htons(1412);

	if(bind(sfd, (struct sockaddr *) &my_addr, sizeof(my_addr)) == -1)
		handle_error("bind");
	char addr[60];
	printf("Binded @%s:%d\n", inet_ntop(AF_INET, &my_addr.sin_addr.s_addr, addr, sizeof(addr) ), ntohs(my_addr.sin_port));

	if(listen(sfd, LISTEN_BACKLOG) == -1)
		handle_error("listen");
	printf("Listening...\n");

	peer_addr_size = sizeof(peer_addr);
	
	cfd = accept(sfd, (struct sockaddr *) &peer_addr, &peer_addr_size);
	if(cfd == -1)
		handle_error("accept");
	printf("Connection made from %s:%d\n\n", inet_ntop(AF_INET, &peer_addr.sin_addr, addr, sizeof(addr)), ntohs(peer_addr.sin_port));
	

	if(send( cfd, send_msg, sizeof(send_msg), 0) == -1)
		handle_error("send");

	if(recv(cfd, recv_msg, sizeof(recv_msg), 0) == -1)
		handle_error("recv");
	printf("Client: %s\n", recv_msg);

	if(close(sfd) == -1)
		handle_error("close");

}
