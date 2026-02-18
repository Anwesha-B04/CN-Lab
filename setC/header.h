#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<sys/types.h>

#define MAX 100

typedef struct msg_buff{
    long msg_type;
    char msg_txt[MAX];
}msg;