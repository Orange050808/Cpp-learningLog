#include<iostream>
#include<string.h>
using namespace std;
class Animal
{
public:
	virtual void speak() = 0;
};

class Dog :public Animal{
public:
	Dog(string name):name(name){

	}
	void speak ()override{
		cout<<"小狗"<<name<<"五女一"<<endl;
	}

private:
	string name;
};
class Pig :public Animal{
public:
	Pig(string name,int age):name(name),age(age){

	}
	void speak ()override{
		cout<<age<<"岁的"<<name<<"靠一边"<<endl;
	}

private:
	string name;
	int age;
};

class Cat :public Animal{
public:
	Cat(string name, string type) : name(name), type(type)
	{
	}
	void speak ()override{
		cout<<type<<"小猫"<<name<<"喵喵喵"<<endl;
	}

private:
	string name;
	string type;
};

class Zoo
{
private:
	Animal**p;
	int Cap;
	int size;
public:
	Zoo(){
		p = new Animal *[1024];
		size = 0;
		Cap = 1024;
	}
	int addAnimal(Animal *animal){
		if (Cap == size)
		{
			return -1;
		}
		p[size++] = animal;
		return 0;
	}
	
	~Zoo(){
		for (int i = 0; i < size; i++)
		{
			p[i]->speak();
			delete p[i];
			
		}
		delete[] p;
	}
};

void test(){
	Zoo *zoo = new Zoo;
	zoo->addAnimal(new Dog("张元英"));
	zoo->addAnimal(new Pig("柳智敏",18));
	zoo->addAnimal(new Cat("蛋神","痞帅"));
	delete zoo;
}

int main()
{
	test();
	system("pause");
	return 0;
}

