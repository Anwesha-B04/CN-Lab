#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<string.h>
#include<netinet/in.h>
#include<sys/types.h>

#define MAX 100

int main(){
    char ip[MAX];
    char response[MAX];

    int cs = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    inet_aton("127.0.0.1", &(saddr.sin_addr));
    saddr.sin_port=1234;

    connect(cs, (struct sockaddr*)&saddr, sizeof(saddr));

    printf("Enter the IP address: ");
    scanf("%s", ip);
    write(cs, ip, strlen(ip)+1);

    read(cs, response, MAX);
    printf("Response received from server: %s", response);
    close(cs);
    return 0;
}