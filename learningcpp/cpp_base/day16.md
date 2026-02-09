# Day16异常 & IO

- ##### C++类型转换

  1. 静态转换（static_cast)

     ​	用于类层次结构中**基类和派生类**之间指针或引用的转换

     > 向上转换时安全的，向下转换是不安全的

     ​	用于基本数据类型之间的转换，如int转为char

     ```cpp
     char a = 'a';
     double d = static_cast<double>(a);
     //static_cast<要转换到的类型>（将谁转换）
     ```

     

     > - **C 风格强转**：几乎不做任何类型检查，会强制转换，即使转换不安全也能通过编译，容易隐藏问题。
     > - **`static_cast`**：在编译时会进行类型安全检查，只有在编译器认为转换是 “合理且安全” 的情况下才会通过。
     > - **C 风格强转** 是 “万能转换”，它相当于 `static_cast`、`const_cast` 和 `reinterpret_cast` 的组合

     

  2. 动态转换（dynamic_cast)

     ​	主要用于类层次间的上行转换和下行转换

     > - 在类层次间进行上行转换时，dynamic_cast和static_cast的效果是一样的
     >
     > - 在进行下行转换时，dynamic_cast具有类型检查的功能，比static_cast更安全
     >
     > - 基础类型不能使用动态转换
     >
     > - ###### 发生多态时可以向下动态转换

  3. 常量转换（const_cast)

     ​	用来修改类型的const属性

     > - 常量指针被转化成非常量指针，并且仍然指向原来的对象
     > - 常量引用被转换成非常量引用，并且仍然指向原来的对象；

     **注意:**不能直接对非指针和非引用的变量使用const_cast操作符去直接移除它的const.

     ```cpp
     //常量指针转换成非常量指针
     void test01(){
     	
     	const int* p = NULL;
     	int* np = const_cast<int*>(p);
     	int* pp = NULL;
     	const int* npp = const_cast<const int*>(pp);
     	const int a = 10;  //不能对非指针或非引用进行转换
     	//int b = const_cast<int>(a); 
     
     void test02(){
     int num = 10;
     	int & refNum = num;
     
     	const int& refNum2 = const_cast<const int&>(refNum);
     	
     }
     ```

  4. 重新解释转换（reinterpret_cast）

     ​	主要用于将一种数据类型从一种类型转换为另一种类型。

     >  它可以将一个指针转换成一个整数，也可以将一个整数转换成一个指针.

     ```cpp
     int a = 10;
     int *p = reinterpret_cast<int*>(a);//p=10；指向内存为10的地址，通常无效
     ```

  ---
  
- ### 异常

  ##### 	异常处理就是处理程序中的错误。所谓错误就是指在程序运行的过程中发生的一些异常事件

  > ​	C语言处理异常方法的缺陷
  >
  > - 返回值意思不明确
  > - 返回值只能返回一条信息
  > - 返回值可以忽略

  1. 异常的基本语法及流程

     1. 把有可能出现异常的代码块放到try中
     2. 抛出异常 `throw 10;//抛出int类型的异常`
     3. `catch(int)`//接收一个int类型的异常
        - 当 `throw` 被执行时，程序会立即中断当前函数的执行流程，转而寻找匹配的 `catch` 块。
        - `try` 块中某一行代码抛出异常时，该行**之后**的所有代码都会被跳过，无论异常是来自函数内部还是直接 `throw`；

  2. 异常的优势

     1. 用户不知道返回值是什么意思，异常可以抛出对象，可以有很多信息

     2. 返回值用户可以忽略但异常不能忽略，如果忽略给你报错

        > 如果匹配的处理未找到，则运行函数terminate将自动被调用，其缺省功能调用abort终止程序。

     3. 处理不了的异常，可以在catch的最后一个分支，使用throw，向上抛。

  3. 异常的严格类型匹配

     ​	catch（...)//接受其他类型的异常

  4. 异常的接口声明

     ```cpp
     void func () throw(int,char){//只允许抛出int或char异常
         ...
             throw 10.2f;//报错
     }
     ```

  5. 栈解旋

     ​	在抛出异常的函数中，如果抛出异常之后，但函数没有结束，这时，栈上申请的对象都会被释放这就叫栈解旋

     ```cpp
     class Maker
     {
     public:
     	Maker()
     	{
     		cout << "Maker的构造" << endl;
     	}
     	Maker(const Maker &m)
     	{
     		cout << "Maker的拷贝构造" << endl;
     	}
     	~Maker()
     	{
     		cout << "Maker的析构" << endl;
     	}
     };
     
     void func()
     {
     	Maker m;
     	throw m;//这个m是Maker m拷贝一份的
     
     	cout << "func函数结束" << endl;
     }
     void test()
     {
     	try
     	{
     		func();
     		cout << "func()代码后" << endl;
     	}
     	catch (Maker)
     	{
     		cout << "接收一个Maker类型的异常" << endl;
     	}
     }
     ```

  6. 异常对象的生命周期

     1. 产生三个对象

     ```cpp
     //产生三个对象
     void func1()
     {
     	Maker m;//第一个对象，在异常接收前被释放
     	throw m;//第二个对象，是第一个对象拷贝过来的
     }
     
     void test01()
     {
     	try
     	{
     		func1();
     	}
     	catch (Maker m1)//第三个对象，是第二个对象拷贝过来的
     	{
     		cout << "接收一个Maker类型的异常" << endl;
     		//第二个和第三个对象在catch结束时释放
     	}
     }
     ```
     2. 产生两个对象
  
     ```cpp
     void func2()
     {
     	//第一个对象
     	throw Maker();//匿名对象
     }
     
     void test02()
     {
     	try
     	{
     		func2();
     	}
     	catch (Maker m1)//第二个对象
     	{
     		cout << "接收一个Maker类型的异常" << endl;
     		//第一个和第二个对象在catch结束时释放
     
     	}
     }
     ```
  
     3. 产生一个对象(最常用)
  
     ```cpp
     void func3()
     {
     	throw Maker();//匿名对象
     }
     
     void test03()
     {
     	try
     	{
     		func3();
     	}
     	catch (Maker &m1)
     	{
     		cout << "接收一个Maker类型的异常" << endl;
     	}
     }
     ```
     4. 编译器不允许对栈中的匿名对象取址，只能对堆
  
     ```cpp
     void func4()
     {
     	//编译器不允许对栈中的匿名对象取地址操作
     	//throw Maker();//匿名对象
     	//编译器允许对堆区中的匿名对象取地址操作
     	throw new Maker();
     }
     
     void test04()
     {
     	try
     	{
     		func4();
     	}
     	catch (Maker *m1)
     	{
     		cout << "接收一个Maker类型的异常" << endl;
     
     		delete m1;
     	}
     ```
  
  7. 异常的多态
  
     ```cpp
     //异常的基类
     class Father
     {
     public:
     	virtual void printM()
     	{
     
     	}
     };
     //1.有继承
     class SonNULL :public Father
     {
     public:
     	virtual void printM()//2.重写父类的虚函数
     	{
     		cout << "空指针异常" << endl;
     	}
     };
     
     class SonOut :public Father
     {
     public:
     	virtual void printM()
     	{
     		cout << "越位溢出" << endl;
     	}
     };
     
     void func(int a,int b)
     {
     	if (a == 0)
     	{
     		throw SonNULL();
     	}
     	
     	if (b == 0)
     	{
     		throw SonOut();
     	}
     	
     }
     
     void test()
     {
     	int a = 0;
     	int b = 10;
     	try
     	{
     		func(a,b);
     	}
     	catch (Father &f)//3.父类引用指向子类对象
     	{
     		f.printM();
     	}
     }
     ```
  
  8. 系统提供的标准异常库
  
  













































