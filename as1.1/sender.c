#include "header.h"

void binary(int n, char bin[]){
    int i=0;
    if(n==0){
        strcpy(bin, "0");
        return;
    }
    while(n>0){
        bin[i] = (n&1)+'0';
        n = n>>1;
        i++;
    }
    bin[i] = '\0';
    for(int j=0; j<i/2; j++){
        char temp = bin[j];
        bin[j] = bin[i-j-1];
        bin[i-j-1] = temp;
    }
}

int main(){
    printf("Enter the decimal number: ");
    char bin[MAX];
    int n;
    scanf("%d", &n);
    msg m;
    int msgid = msgget(1234, IPC_CREAT|0666);
    //Binary
    m.msg_type=1;
    binary(n, bin);
    sprintf(m.msg_txt, "%s", bin);
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    //Octal
    m.msg_type=2;
    sprintf(m.msg_txt, "%o", n);
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    //Hexadecimal
    m.msg_type=3;
    sprintf(m.msg_txt, "%X", n);
    msgsnd(msgid, &m, sizeof(m.msg_txt), 0);
    printf("Binary, Octal, and Hex values sent to message queue.\n");
    return 0;
}