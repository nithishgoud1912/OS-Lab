#include "page-input.h"
int main(void){
    int n,size;
    printf("Enter the total number of pages:");
    if (!read_page_number(1, MAX_REFERENCES, &n, "reference count"))
        return 1;
    int pages[n];
    printf("Enter the frame size:");
    if (!read_page_number(1, MAX_FRAMES, &size, "frame count"))
        return 1;
    int hit=0,fault=0;
    int frames[size];
    for(int i=0;i<size;i++){
        frames[i]=-1;
    }
    printf("Enter the page numbers:\n");
    for(int i=0;i<n;i++){
        if (!read_page_number(0, INT_MAX, &pages[i], "page number"))
            return 1;
    }
    int idx = 0, check = 0;
    for(int i=0;i<n;i++){
        for(int j =0; j<size;j++){
            if(pages[i]==frames[j]){
                check = 1;
                break;
            }
        }
        if(check==0){
            frames[idx]=pages[i];
            idx=(idx+1)%size;
            fault++;
        }
        else{
            hit++;
        }
        check = 0;
    }
    printf("Total hits = %d\n",hit);
    printf("Total faults = %d\n",fault);
    printf("Hit percentage = %.2f\n",(float)hit/n*100);
    return 0;
}