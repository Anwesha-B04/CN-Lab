#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/un.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

#define BUFFER_SIZE 100

void bit_stuff(char input[], char output[]){
    int i=0 , j=0, count =0;
    for(i=0; input[i]!='\0'; i++){
        output[j++] = input[i];
        if(input[i]=='1'){
            count++;
            if(count==5){
                output[j++]='0';
                count=0;
            }
        }
        else{
            count = 0;
        }
    }
    output[j] = '\0';
}

int main(){
    char data[BUFFER_SIZE], stuffed[BUFFER_SIZE];
    //1.Create Server Socket
    int ss = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in saddr, caddr;
    saddr.sin_family = AF_INET;
    inet_aton("127.0.0.1", &(saddr.sin_addr));
    saddr.sin_port = 1234;

    //2.Bind
    bind(ss, (struct sockaddr *)&saddr, sizeof(saddr));

    //3.Listen
    listen(ss, 1);
    printf("Waiting for client...\n");

    socklen_t clen = sizeof(caddr);
    //4.Accept
    int ts = accept(ss, (struct sockaddr *)&caddr, &clen);

    //5.Read
    read(ts, data, BUFFER_SIZE);
    printf("Received bit-stream from the user: %s\n", data);
    bit_stuff(data, stuffed);

    //6.Write
    write(ts, stuffed, strlen(stuffed)+1);
    printf("Sent bit-stuffed data to the client: %s\n", stuffed);
    
    //7.Close
    close(ss);
    close(ts);
    return 0;
}
