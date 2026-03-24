#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    // Tạo socket theo giao thức UDP
    int receiver = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // Khai báo địa chỉ bên nhận
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(9090);

    bind(receiver, (struct sockaddr *)&addr, sizeof(addr));

    // Nhận tin nhắn
    char buf[100];
    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);
    int ret = recvfrom(receiver, buf, sizeof(buf)-1, 0,
                       (struct sockaddr *)&sender, &sender_len);
    buf[ret] = '\0';
    printf("%s\n", buf);

    sendto(receiver, buf, ret, 0, (struct sockaddr *)&sender, sender_len);

    close(receiver);
    return 0;
}