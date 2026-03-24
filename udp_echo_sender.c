#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include<time.h>

int main() {
    int sender = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    // Khai báo địa chỉ bên nhận
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(9090);
    // Gửi tin nhắn
    char buf[256];
    printf("Enter message: ");
    fgets(buf, sizeof(buf), stdin);
    sendto(sender, buf, strlen(buf), 0, (struct sockaddr *)&addr, sizeof(addr));

    char recv_buf[256];
    struct sockaddr_in server_addr;
    socklen_t server_len = sizeof(server_addr);
    int ret = recvfrom(sender, recv_buf, sizeof(recv_buf)-1, 0,
                       (struct sockaddr *)&server_addr, &server_len);

    recv_buf[ret] = '\0';
    printf("Server echoed: %s\n", recv_buf);

    close(sender);
}