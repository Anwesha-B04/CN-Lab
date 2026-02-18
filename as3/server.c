#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/un.h>
#include<sys/socket.h>

#define BUFFER_SIZE 200
#define SOCKET_PATH "crc_socket"

void crc(char data[], char divisor[], char codeword[]){
    char temp[BUFFER_SIZE];
    int data_len = strlen(data);
    int div_len = strlen(divisor);
    strcpy(temp, data);
    for(int i=0; i<div_len-1; i++){
        strcat(temp, "0");
    }
    char remainder[BUFFER_SIZE];
    strcpy(remainder, temp);
    for(int i=0; i<data_len; i++){
        if(remainder[i]=='1'){
            for(int j=0; j<div_len; j++){
                remainder[i+j]=
                ((remainder[i+j]==divisor[j])?'0':'1');
            }
        }
    }
    strncpy(codeword, data, data_len);
    strncpy(codeword+data_len, remainder+data_len, div_len-1);
    codeword[data_len+div_len-1] = '\0';
}

int main(){
    char data[BUFFER_SIZE], divisor[BUFFER_SIZE], codeword[BUFFER_SIZE];
    //1.Create Server Socket
    int ss = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un saddr;
    saddr.sun_family = AF_UNIX;
    strcpy(saddr.sun_path, SOCKET_PATH);

    unlink(SOCKET_PATH);

    //2.Bind
    bind(ss, (struct sockaddr *)&saddr, sizeof(saddr));
    //3.Listen
    listen(ss, 1);
    printf("Server waiting for client...\n");
    //4.Create Temporary Socket (Accept)
    int ts = accept(ss, NULL, NULL);
    //5.Read data
    read(ts, data, BUFFER_SIZE);
    printf("Received dataword from client: %s\n", data);
    //6. Read divisor
    read(ts, divisor, BUFFER_SIZE);
    printf("Received divisor from client: %s\n", divisor);
    //7. Perform crc
    crc(data, divisor, codeword);
    //8. Write
    write(ts, codeword, strlen(codeword)+1);
    printf("Sent codeword to client: %s\n", codeword);
    //9.Close
    close(ss);
    close(ts);
    unlink(SOCKET_PATH);
    return 0;
}