#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/un.h>
#include<sys/socket.h>

#define BUFFER_SIZE 200
#define SOCKET_PATH "crc_socket"

int main(){
    char data[BUFFER_SIZE], divisor[BUFFER_SIZE], codeword[BUFFER_SIZE];
    //1.Create Client Socket
    int cs = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);

    //2.Connect
    connect(cs, (struct sockaddr *)&saddr, sizeof(saddr));

    printf("Enter the dataword: ");
    scanf("%s", data);
    printf("Enter the divisor: ");
    scanf("%s", divisor);

    //3.Write dataword
    write(cs, data, strlen(data)+1);
    usleep(10000);
    //4.Write divisor
    write(cs, divisor, strlen(divisor)+1);

    //5.Read
    read(cs, codeword, BUFFER_SIZE);
    printf("Received CRC Codeword from server: %s\n", codeword);
    
    //6.Close
    close(cs);
    return 0;
}