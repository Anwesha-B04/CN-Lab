#include "header.h"

int main(){
    int msgid = msgget(1234, IPC_CREAT|0666);
    msg m;
    char names[MAX][MAX], temp[MAX];
    while(msgrcv(msgid, &m, sizeof(m.msg_txt), 1, IPC_NOWAIT)==-1){
        if(errno==ENOMSG){
            sleep(1);
        }
        else{
            perror("msgrcv");
            exit(1);
        }
    }
    printf("Names received successfully.\n");
    char *token = strtok(m.msg_txt, " ");
    int n = atoi(token);
    for(int i=0; i<n; i++){
        token = strtok(NULL, " ");
        strcpy(names[i], token);
    }
    //BUBBLE SORT
    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++){
            if(strcmp(names[i], names[j])> 0){
                strcpy(temp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], temp);
            }
        }
    }
    m.msg_type=3;
    strcpy(m.msg_txt, "");
    for(int i=0; i<n; i++){
        sprintf(m.msg_txt+strlen(m.msg_txt), " %s", names[i]);
    }
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Sorted names sent successfully.\n");
    return 0;
}