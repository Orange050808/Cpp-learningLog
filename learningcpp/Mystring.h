#pragma once
#include<iostream>
#include<string.h>
using namespace std;
class Mystring
{
private:
    char*pM;
    int Msize;
public:
    Mystring();
    Mystring(const char*);
    Mystring(int n,char c);//n个c组成的字符串
    Mystring(const Mystring& str);
    Mystring &operator= (const Mystring & str);
    Mystring &operator= (const char* str);
    Mystring operator+ (const Mystring & str)const;
    Mystring operator+ (const char*)const;

    Mystring &operator+= (const char*);
    Mystring &operator+=(const Mystring & str);
    friend istream& operator>>(istream&in,Mystring&str);//注意读取流最好采用友元函数
    friend ostream& operator<<(ostream&out,Mystring&str);
    int size()const;
    ~Mystring();

};
istream& operator>>(istream&in,Mystring&str);
ostream& operator<<(ostream&out,Mystring&str);
Mystring::Mystring()
{  
    Msize=0;
    pM=new char;
    pM[0]='\0';
}
Mystring:: Mystring(const char*str){
    this->Msize=strlen(str);
    pM=new char[Msize+1];
    strcpy(pM,str);
}
Mystring::Mystring(int n,char c)//n个c组成的字符串
{
    pM=new char[n+1];
    memset(pM,c,n);
    pM[n]='\0';
}

Mystring::Mystring(const Mystring&str){
    pM=new char[strlen(str.pM)+1];
    strcpy(pM,str.pM);
    Msize=str.Msize;
}

Mystring & Mystring:: operator= (const Mystring & str){//注意成员重载在全局实现的格式！
    if(this == &str){ 
        return *this;
    }
    if(pM!=NULL){
        delete[](pM);
        pM=NULL;
    }
    pM=new char[strlen(str.pM)+1];
    strcpy(pM,str.pM);
    Msize=str.Msize;
    return *this;
}
Mystring & Mystring:: operator= (const char* str){
    if (strcmp(pM,str)==0)
    {
        return *this;
    }
    
    if(pM!=NULL){
        delete[](pM);
        pM=NULL;
    }
    pM=new char[strlen(str)+1];
    strcpy(pM,str);
    Msize=strlen(str);
    return *this;
}

Mystring Mystring:: operator+ (const Mystring & str)const{
    int Newsize=strlen(pM)+strlen(str.pM);
    Mystring MyNewstr;
    MyNewstr.Msize=Newsize;
    MyNewstr.pM=new char[Newsize+1];
    strcpy(MyNewstr.pM,this->pM);
    strcat(MyNewstr.pM,str.pM);
    return MyNewstr;
}
 Mystring Mystring:: operator+ (const char*str)const{
    int Newsize=strlen(pM)+strlen(str);
    Mystring MyNewstr;
    MyNewstr.Msize=Newsize;
    MyNewstr.pM=new char[Newsize+1];
    strcpy(MyNewstr.pM,this->pM);
    strcat(MyNewstr.pM,str);
    return MyNewstr;
}

 
Mystring &Mystring:: operator+=(const Mystring & str)
{
    int Newsize=strlen(pM)+strlen(str.pM);
    char*New_pM=new char[Newsize+1];
    strcpy(New_pM,this->pM);
    strcat(New_pM,str.pM);
    if(pM!=NULL){
        delete[](pM);
    }
    pM=New_pM;
    this->Msize=Newsize;
    return *this;
}
Mystring & Mystring:: operator+= (const char*str){
    int Newsize=strlen(pM)+strlen(str);
    char*New_pM=new char[Newsize+1];
    strcpy(New_pM,this->pM);
    strcat(New_pM,str);
    if(pM!=NULL){
        delete[](pM);
    }
    pM=New_pM;
    this->Msize=Newsize;
    return *this;
}

istream& operator>>(istream&in,Mystring&str){
     char temp[1024];
    in >> temp;
    if(str.pM != NULL){
        delete[] str.pM;
    }
    str.Msize = strlen(temp);
    str.pM = new char[str.Msize + 1];
    strcpy(str.pM, temp);
    return in;
}
ostream& operator<<(ostream&out,Mystring&str){
    out<<str.pM;
    return out;
}

int Mystring:: size()const{
    return Msize;
}

Mystring::~Mystring()
{
    if(pM!=NULL){
        delete[](pM);
        pM=NULL;
    }
}
