#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/un.h>
#include<netinet/in.h>
#include<arpa/inet.h>

#define BUFFER_SIZE 100

int main(){
    char data[BUFFER_SIZE], stuffed[BUFFER_SIZE];
    //1.Create Client Socket
    int cs = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    inet_aton("127.0.0.1", &(saddr.sin_addr));
    saddr.sin_port = 1234;
    //2.Connect
    connect(cs, (struct sockaddr *)&saddr, sizeof(saddr));
    printf("Enter the bitstream: ");
    scanf("%s", data);
    //3.Write
    write(cs, data, strlen(data)+1);
    //4.Read
    read(cs, stuffed, BUFFER_SIZE);
    printf("Bit-Stuffed stream received from server: %s\n", stuffed);
    //5.Close
    close(cs);
    return 0;
}
