#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include<time.h>
#define TARGET "0123456789"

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
    
    //xu ly
    char leftover[10] = ""; // buffer tạm giữ tối đa 9 ký tự cuối
    int total_count = 0;
    char buf[100];
    int n;

    while ((n = recv(client, buf, sizeof(buf)-1, 0)) > 0) {
        buf[n] = '\0';
        char combined[1024 + 10];
        strcpy(combined, leftover);
        strcat(combined, buf);
        int len = strlen(TARGET);
        for (int i = 0; i <= strlen(combined) - len; i++) {
            if (strncmp(&combined[i], TARGET, len) == 0) {
                total_count++;
            }
        }
        int combined_len = strlen(combined);
        if (combined_len >= len-1) {
            strncpy(leftover, &combined[combined_len - (len-1)], len-1);
            leftover[len-1] = '\0';
        } else {
            strcpy(leftover, combined);
        }
    }
        printf("Total count so far: %d\n", total_count);

    close(client);
    close(server_socket);

    return 0;
}