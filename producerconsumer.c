#include<stdio.h>
#include<stdlib.h>
int mutex=1;
int empty;
int full;
int buffer[10];
int in=0;
int out=0;
int wait(int s){
    while(s<=0);
    return --s;
}
int signal(int s){
    return ++s;
}
void main(){
    int item;
    printf("enter the buffer size");
    int n;
    scanf("%d",&n);
    empty=n;
    full=0;
    while(1){
        printf("enter your choice \n 1.Producer 2.Consumer 3.EXIT");
        int choice;
        scanf("%d",&choice);
        switch(choice){
            case 1:
            if(in>=n){
                printf("the buffer is full ");
                break;
            }
            empty=wait(empty);
            mutex=wait(mutex);
            printf("enter the item");
            scanf("%d",&item);
            buffer[in]=item;
            in++;
            mutex=signal(mutex);
            full=signal(full);
            break;
            case 2:
            if(out>=in){
                printf("the buffer is empty");
                break;
            }
            full=wait(full);
            mutex=wait(mutex);
            item=buffer[out];
            out++;
            mutex=signal(mutex);
            empty=signal(empty);
            break;
            case 3:
            exit(0);


        }
    }
}