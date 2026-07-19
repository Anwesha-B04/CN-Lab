#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(){
    char data[BUFFER_SIZE], divisor[BUFFER_SIZE], codeword[BUFFER_SIZE];

    int cs = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(cs, (struct sockaddr*)&saddr, sizeof(saddr));

    printf("Enter the data: ");
    scanf("%s", data);

    printf("Enter the divisor: ");
    scanf("%s", divisor);

    write(cs, data, strlen(data)+1);

    usleep(10000);

    write(cs, divisor, strlen(divisor)+1);

    read(cs, codeword, BUFFER_SIZE);
    printf("Received codeword from server: %s\n", codeword);

    close(cs);
    return 0;
}
