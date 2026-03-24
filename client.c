#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

int main(int argc, char* argv[]) {
    //tao socket
    int client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    //thong tin server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(9000);

    //ketnoi toi sv
    int connect_ret = connect(
        client_socket, 
        (struct sockaddr*) &server_addr, 
        sizeof(server_addr)
    );
    if(connect_ret < 0) exit(1);
    else printf("Connected to server : %s:%s\n", argv[1], argv[2]);
    
    char *data = 
    "SOICTSOICT012345678901234567890123456789012345"
    "6789SOICTSOICTSOICT012345678901234567890123456"
    "7890123456789012345678901234567890123456789012"
    "3456789SOICTSOICT01234567890123456789012345678";

    int chunk_size = 50;
    int len = strlen(data);
    for (int i = 0; i < len; i += chunk_size) {
        send(client_socket, data + i, chunk_size, 0);
    }

    close(client_socket);
    return 0;
}