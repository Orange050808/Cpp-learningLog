#include <iostream>
#include <stdlib.h>
#include <string.h>
typedef struct teacher
{
    char *name;
    char ** students;
}teacher;
void allocateSpace(teacher ***TeacherArray){
    teacher **ts =(teacher**)malloc(sizeof(teacher*)*3);
    
    for (int i = 0; i < 3; i++)
    {       
    // 给老师分配内存
    ts[i]=(teacher*)malloc(sizeof(teacher));
    
    ts[i]->name=(char*)malloc(sizeof(char)*64);
    sprintf(ts[i]->name,"老师_0%d",i+1);

     //给学生分配内存
    ts[i]->students=(char**)malloc(sizeof(char*)*4);
        for (int j = 0; j < 3; j++)
        {
            ts[i]->students[j]=(char*)malloc(sizeof(char)*64);
            sprintf(ts[i]->students[j],"%s_学生_0%d",ts[i]->name,j+1);
        }      
    }
    *TeacherArray=ts;
}
void printTeacherArray(teacher**teacherarray){
    for(int i=0;i<3 ;i++){
        printf("教师：%s\n",teacherarray[i]->name);
        for (int j = 0; j < 3; j++)
        {
             printf("学生：%s",teacherarray[i]->students[j]);
             printf("\n");
        } 
    }
}
void myfree(teacher *** ats){
    teacher **ts=*ats;
    for(int i=0;i<3;i++){

        for(int j=0;j<3;j++){
            if(ts[i]->students[j]!=NULL){
                free(ts[i]->students[j]);
            }

        }
    free(ts[i]->name);
    free(ts[i]->students);
    free(ts[i]);
    }
    free(ts);
}
void test01()
{
    teacher **TeacherArray = NULL;
    allocateSpace(&TeacherArray);
    printTeacherArray(TeacherArray);
    myfree(&TeacherArray);
    TeacherArray=NULL;
}

int main() {
    test01();
    return 0;
}