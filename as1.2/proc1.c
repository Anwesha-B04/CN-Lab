#include "header.h"

int main(){
    int msgid = msgget(1234, IPC_CREAT|0666);
    msg m;
    char names[MAX][MAX];
    int rolls[MAX];
    int n;
    printf("Enter the number of students: ");
    scanf("%d", &n);
    for(int i=0; i<n; i++){
        printf("Enter the name of student %d: ", i+1);
        scanf("%s", names[i]);
        printf("Enter the roll number: ");
        scanf("%d", &rolls[i]);
    }
    //Send names
    m.msg_type=1;
    sprintf(m.msg_txt, "%d", n);
    for(int i=0; i<n; i++){
        sprintf(m.msg_txt+strlen(m.msg_txt), " %s", names[i]);
    }
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Names sent successfully.\n");
    //Send roll
    m.msg_type=2;
    sprintf(m.msg_txt, "%d", n);
    for(int i=0; i<n; i++){
        sprintf(m.msg_txt+strlen(m.msg_txt), " %d", rolls[i]);
    }
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Roll numbers sent successfully.\n");
    //Receive Sorted names
    while(msgrcv(msgid, &m, sizeof(m.msg_txt), 3, IPC_NOWAIT)==-1){
        if(errno==ENOMSG){
            sleep(1);
        }
        else{
            perror("msgrcv");
            exit(1);
        }
    }
    printf("Sorted names: %s\n", m.msg_txt);
    //Receive Sorted Rolls
    while(msgrcv(msgid, &m, sizeof(m.msg_txt), 4, IPC_NOWAIT)==-1){
        if(errno==ENOMSG){
            sleep(1);
        }
        else{
            perror("msgrcv");
            exit(1);
        }
    }
    printf("Sorted Roll numbers: %s\n", m.msg_txt);

    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}