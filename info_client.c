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
    

    char cwd[256];
    getcwd(cwd, sizeof(cwd));
    DIR *d;
    struct dirent *dir;
    struct stat st;
    char buf[2000] = "";
    sprintf(buf, "%s\n", cwd);
    d = opendir("."); // "." = thư mục hiện tại
    while ((dir = readdir(d)) != NULL) {
        if (strcmp(dir->d_name, ".") == 0 ||
            strcmp(dir->d_name, "..") == 0) continue;
        stat(dir->d_name, &st);
        char line[1000];
        sprintf(line, "%s - %ld bytes\n", dir->d_name, st.st_size);
        strcat(buf, line);
    }

    send(client_socket, buf, strlen(buf), 0);
    
    closedir(d);
    close(client_socket);
    return 0;
}