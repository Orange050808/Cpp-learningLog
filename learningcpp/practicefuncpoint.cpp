#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int Int_cmp(void*a,void*b){
    int *aa=(int*)a;
    int *bb=(int*)b;
    return *aa<*bb;
}

void selectSort(void* arr,int elemSize,int len,int(*cmp)(void*,void*))
{
    char*p=(char*)arr;
    for (int i = 0; i < len; i++)
    {
        int minOrmax=i;
        for (int j = i+1; j < len; j++)
        {
            if(cmp(p+elemSize*j,p+elemSize*minOrmax)){
                minOrmax = j;
            }
        }
        char* temp=(char*)malloc(elemSize);
        if (i!=minOrmax)
        {
            char * pi=p+elemSize*i;
            char * pminORmax = p+minOrmax*elemSize;
            
            memcpy(temp,pi,elemSize);
            memcpy(pi,pminORmax,elemSize);
            memcpy(pminORmax,temp,elemSize);
            free(temp);
            temp=NULL;
        }
        
    }
    
}

void test01()
{
    int arr[]={10,4,2,5,7,21,56,342,12,21,65,51};
    int len=sizeof(arr)/sizeof(arr[0]);
    selectSort(arr,sizeof(int),len,Int_cmp);
    for (int i = 0; i < len; i++)
    {
        printf("%d ",arr[i]);
    }
    
}
int main()
{
    test01();
    return 0;
}