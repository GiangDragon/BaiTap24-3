#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include<time.h>

int main() {
    //tao socket
    int server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    
    //thong tin server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(9000);

    //bind socket toi mang
    int bind_ret = bind(
        server_socket, 
        (struct sockaddr*)&server_addr, 
        sizeof(server_addr));

    //chuyen socket qua tt doi ket noi
    int listen_ret = listen(server_socket, 5);

    //chap nhan ket noi
    int client = accept(server_socket, NULL, NULL);


    //Nhan du lieu
    char cl_msg[2000];
    int rcv_ret = recv(client, &cl_msg, sizeof(cl_msg), 0);
    cl_msg[rcv_ret] = '\0';
    
    //xu ly
    char* line;
    char* token;
    line = strtok(cl_msg, "\n");
    printf("%s\n", line);

    while((line = strtok(NULL, "\n")) != NULL) {
        printf("%s\n", line);
    }


    close(client);
    close(server_socket);

    return 0;
}