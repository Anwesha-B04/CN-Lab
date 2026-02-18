#include "header.h"

int main(){
    int msgid = msgget(1234, IPC_CREAT|0666);
    msg m;
    int rolls[MAX], temp;
    while(msgrcv(msgid, &m, sizeof(m.msg_txt), 2, IPC_NOWAIT)==-1){
        if(errno==ENOMSG){
            sleep(1);
        }
        else{
            perror("msgrcv");
            exit(1);
        }
    }
    printf("Roll numbers received successfully.\n");
    char *token = strtok(m.msg_txt, " ");
    int n = atoi(token);
    for(int i=0; i<n; i++){
        token = strtok(NULL, " ");
        rolls[i] = atoi(token);
    }
    //Bubble Sort
    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++){
            if(rolls[i]>rolls[j]){
                temp = rolls[i];
                rolls[i] = rolls[j];
                rolls[j] = temp;
            }
        }
    }

    m.msg_type=4;
    strcpy(m.msg_txt, "");
    for(int i=0; i<n; i++){
        sprintf(m.msg_txt+strlen(m.msg_txt), " %d", rolls[i]);
    }
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Sorted roll numbers sent successfully.\n");
    return 0;
}