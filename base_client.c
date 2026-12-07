#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define LISTEN_BACKLOG 50
#define BUFFER_SIZE 500
#define handle_error(msg) \
	do{perror(msg); exit(EXIT_FAILURE);} while(0)

int main(){
	int sfd, cfd;
	struct sockaddr_in my_addr, peer_addr;
	socklen_t addlen;
	char recv_msg[BUFFER_SIZE];
	char send_msg[] = "This is client sending a message through TCP";

	memset(&recv_msg, 0, BUFFER_SIZE);

	printf("Client starting...\n");
	sfd = socket(AF_INET, SOCK_STREAM, 0);
	if(sfd == -1)
		handle_error("socket");
	printf("Socket created...\n");

	memset(&my_addr, 0, sizeof(my_addr));
	my_addr.sin_family = AF_INET;
	inet_pton(AF_INET, "127.1.4.2", &my_addr.sin_addr.s_addr);
	my_addr.sin_port = htons(14121);

	if(bind(sfd, (const struct sockaddr *)&my_addr, sizeof(my_addr)) == -1)
		handle_error("bind");
	char addr[60];
	printf("Binded @]%s:%d\n", inet_ntop(AF_INET, &my_addr.sin_addr.s_addr, addr, sizeof(addr)), ntohs(my_addr.sin_port));


	peer_addr.sin_family = AF_INET;
	inet_pton(AF_INET, "127.0.0.1", &peer_addr.sin_addr.s_addr);
	peer_addr.sin_port = htons(1412);
	if(connect(sfd, (const struct sockaddr*)&peer_addr, sizeof(peer_addr)) == -1)
		handle_error("accept");
	printf("connected to %s:%d\n\n", inet_ntop(AF_INET, &peer_addr.sin_addr.s_addr, addr,  sizeof(addr)), ntohs(peer_addr.sin_port));

	if(recv(sfd, &recv_msg, sizeof(recv_msg), 0) == -1)
			handle_error("recv");
	printf("Server: %s", recv_msg);
	
	if( send(sfd, &send_msg, sizeof(send_msg), 0) == -1)
		handle_error("send");

	getchar();
	return 0;

}
