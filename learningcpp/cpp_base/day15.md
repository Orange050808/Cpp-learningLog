# Day15模板

- 模板的概念

  	1. 函数或类是通用的，但是里面的数据类型有多种状态
  	1. 模板有函数和类两种

- #### 函数模板

  1. 函数模板实际上就是建立一个通用函数，其函数类型和形参类型不具体指定，用一个虚拟的类型来代表。这个通用函数就称为函数模板。

  2. Template\<class/typename T> //让编译器看到这句话紧跟的函数里面有T不要报错

  3. 如果需要处理嵌套的依赖类型，必须用 `typename`

  4. 编译器会根据实参自动推导数据类型

  5. ##### 显式指定类型

     ```cpp
     mySwap<int>(a,b)//<>用参数列表告诉编译器我只传int类
     mySwap<double>(a,b)//报错！指定类型传入时不能不一致
     //调用时必须让编译器知道泛型T是什么类型
     ```

  6. 编译器会对函数模板和类模板进行二次编译

     > 在函数模板定义进行第一次编译，函数模板被调用时进行第二次编译

  7. ##### 隐式转换

     1. 如果使用参数列表指定数据类型，那么实参中可以隐式转换
     2. 如果转换成功就调用，不成功就报错
     3. 如果参数类型是引用，那么不能隐式转换（引用是给空间取别名）

  8. ####  普通函数和函数模板的区别

     - 普通函数可以进行隐式转换，函数模板不能直接的进行隐式转换

  9. #### 普通函数和函数模板的调用规则

     1. 模板可与普通函数重载，编译器优先匹配普通函数，无匹配时才实例化模板
     2. 可以使用<>空参数列表调用函数模板
     3. 函数模板之间也可以进行重载
     4. 如果函数模板可以产生更好的匹配，优先调用函数模板

  10. ##### 模板的实现机制

      - 编译器并不是把函数模板处理成能够处理任何类型的函数
      - 函数模板通过具体类型产生不同的函数
      - 编译器会对函数模板进行两次编译，在声明的地方对模板代码本身进行编译，在调用的地方对参数替换后的代码进行编译。

  11. 模板的局限性和解决方法

      - #### 具体化

        > 注意上面的函数模板要有，才能具体化（不建议，因为没有通用性）

        ```cpp
        template<>void func<Maker>(Maker &a,Maker &b){...}
        ```
---

- ### 模板类

  1. 类模板是把类中的数据类型参数化

     ```cpp
     template <class Nametype,class Agetype>
     class Maker{
     public:
         Maker(Nametype name,Agetype age){
             this->name=name;
             this->age=age;
         }
     public:
         Nametype name;
         Agetype age;
     }
     ```
  
  2. 类模板不会自动推导数据类型，函数模板才可以自动推导数据类型
  
  3. 传入的参数类型要程序员自己把握
  
  4. 如果有默认类型，<>可以少写类型
  
  5. `template <class Nametype,class Agetype=int>`
  
  6. 默认类型后面的泛型类型都必须有参数默认类型
  
  7. #### 类模板作为函数参数
  
     - 传入指定的数据类型
  
       ```cpp
       void func(Maker<string,int> &m){
          ...;
       }
       ```
  
     - 参数模板化
  
       ```cpp
       temlate<class T1,class T2>
       void func(Maker<T1,T2> &m){
          ...;
       }
       ```
  
     - 整个类模板化
  
  ####类模板的继承
  
  - 普通类继承类模板
  
    >  要告诉编译器父类的泛型数据类型具体是什么类型
  
  - 类模板继承类模板
  
  ####类模板成员函数的类外实现
  
  - 类模板成员函数在类外实现必须写成函数模板
  
    ```cpp
    template<class Nametype,class Agetype>
    void Maker<Nametype,Agetype>::printMaker(){
    	...;
    }
    ```

  #### 类模板分文件编写问题及解决方法
  
  1. 调用类模板时要进行二次编译，要把泛型的数据类型替换为具体的类型，这时需要知道函数体，但是函数的实现在.cpp中，那么调用类模板的.cpp没有引入实现.cpp，只引入.h这时就会报错。
  
  2. #### 解决方法
  
     ​	把成员函数放到.h中，然后把.h改为.hpp，然后在调用成员函数的地方引入.cpp
  
     > - **`.h`**：通常只放声明（类、函数、常量的声明），实现放在对应的 `.cpp` 文件中。
     > - **`.hpp`**：既放声明也放实现，尤其适合模板和需要 “单文件导入” 的场景。
  
     ​	类的成员函数默认申请为内联函数，在链接时，链接器会对同样的成员函数进行处理，只保留一个函数，所以不会报错

    #### 模板类和友元
  
  1. 友元函数类内实现
  
  2. 友元函数
  
     1. 在函数名和（）之间加上<>
     2. 编译器不知道函数有没有实现，需要知道函数的结构
        - 声明模板类
        - 声明函数模板
        - 在函数名和（）之间加上<>
  
     ```cpp
     #include <iostream>
     
     // 前置声明
     template <typename T>
     class MyClass;
     
     template <typename T>
     void friendFunc(MyClass<T>& obj);
     
     // 模板类定义
     template <typename T>
     class MyClass {
     private:
         T data;
     public:
         MyClass(T val) : data(val) {}
         friend void friendFunc<T>(MyClass<T>& obj);
     };
     
     // 友元函数类外定义
     template <typename T>
     void friendFunc(MyClass<T>& obj) {
         std::cout << "Data from friend function: " << obj.data << std::endl;
     }
     
     int main() {
         MyClass<int> obj(100);
         friendFunc(obj);  // 输出: Data from friend function: 100
         return 0;
     }
     ```
  
     



  

  

  

  ​    































