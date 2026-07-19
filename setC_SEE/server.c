#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void crc(char data[], char divisor[], char codeword[]){
    int data_len = strlen(data);
    int div_len = strlen(divisor);
    char temp[BUFFER_SIZE];
    strcpy(temp, data);
    for(int i=0; i<div_len-1; i++){
        strcat(temp, "0");
    }
    char remainder[BUFFER_SIZE];
    strcpy(remainder, temp);
    for(int i=0; i<data_len; i++){
        if(remainder[i]=='1'){
            for(int j=0; j<div_len; j++){
                remainder[i+j] = 
                ((remainder[i+j]==divisor[j])?'0':'1');
            }
        }
    }
    strncpy(codeword, data, data_len);
    strncpy(codeword+data_len, remainder+data_len, div_len-1);
    codeword[data_len+div_len-1]='\0';
}

int main(){
    char data[BUFFER_SIZE], divisor[BUFFER_SIZE], codeword[BUFFER_SIZE];
    
    int ss = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(ss, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in saddr, caddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;

    bind(ss, (struct sockaddr*)&saddr, sizeof(saddr));

    listen(ss, 1);
    printf("Server waiting for client...\n");

    socklen_t clen = sizeof(caddr);
    int ts = accept(ss, (struct sockaddr*)&caddr, &clen);

    read(ts, data, BUFFER_SIZE);
    printf("Received data from client: %s\n", data);

    read(ts, divisor, BUFFER_SIZE);
    printf("Received divisor from client: %s\n", divisor);

    crc(data, divisor, codeword);

    write(ts, codeword, strlen(codeword)+1);
    printf("Sent codeword to client: %s\n", codeword);
    
    close(ts);
    close(ss);
    return 0;
}