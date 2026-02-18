#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/un.h>
#include<sys/socket.h>

#define SOCKET_PATH "parity_socket"
#define BUFFER_SIZE 100

int main(){
    char buffer[BUFFER_SIZE];
    //1.Create Client Socket
    int cs = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);
    //2.Connect
    connect(cs, (struct sockaddr *)&saddr, sizeof(saddr));
    printf("Enter the bitstream: ");
    scanf("%s", buffer);
    //3.Write
    write(cs, buffer, strlen(buffer)+1);
    //4.Read
    read(cs, buffer, BUFFER_SIZE);

    printf("Bit-stream with parity bit: %s\n", buffer);
    //5.Close socket
    close(cs);
    return 0;
}