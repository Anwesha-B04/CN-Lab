#include "header.h"

void bit_stuff(char input[], char output[]){
    int i, j=0, count=0;
    for(i=0; input[i]!='\0'; i++){
        output[j++] = input[i];
        if(input[i]=='0'){
            count++;
            if(count==5){
                output[j++] = '1';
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
    char data[MAX], stuffed[MAX];
    int msgid = msgget(1234, IPC_CREAT|0666);
    msg m;
    msgrcv(msgid, &m, sizeof(m.msg_txt), 1, 0);
    printf("Received bit-stream from client: %s\n", m.msg_txt);
    bit_stuff(m.msg_txt, stuffed);
    m.msg_type=2;
    strcpy(m.msg_txt, stuffed);
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Sent bit-stuffed stream to client: %s\n", m.msg_txt);
    return 0;
}