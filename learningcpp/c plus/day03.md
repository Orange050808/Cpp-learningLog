# day03  结构体 & 文件读写
- 结构体赋值问题

  1. 结构体 `s1=s2` 是浅拷贝——逐字节拷贝
  2. 手动赋值——深拷贝 : 

  ``` cpp
  if (p1.name!=NULL)
      {
          free(p1.name);
          p1.name=NULL;
      }
      p1.name=(char*)malloc(sizeof(char)*(strlen(p2.name)+1));
      strcpy(p1.name,p2.name);
      p1.age=p2.age;
  ```
  
- 内存对齐

  1. 内存对齐是操作系统为了提高访问内存的策略。如果没有对齐，为了访问一个变量可能产生二次访问。

  2. 内存对齐原则

     > 第一个属性开始从0开始计算偏移量
     >
     > 第二个属性要放在该属性大小与对齐模数比取小的值的整数倍上（默认是8，可改为2的n次方）
     >
     > 当所有属性都计算完毕后，整体二次偏移，将上面的结果扩充到这个结构体中最大数据类型与对齐模数取小值的整数倍

  3. 如果结构体中嵌套子结构体，计算偏移量只需将子结构体的属性拉出来计算

- 文件操作概念

  1. 文件调用流程

     > fopen ->OS->文件 调用
     >
     > 文件->OS->FILE*   传回

  2. 文件**I/O** 

     > I 代表写文件 O代表读文件

  3. 在Windows下，文件的换行符是\r\n；在Linux下，文件的换行符是\n

  4. 文件缓冲区

     >  提高硬盘寿命，提高运行效率

- **fopen** 

  ​	FILE ***** fopen**(**const char ***** filename**,** const char ***** mode**);**
  
  
  ​	void perror(const char *s);
  
  
  | 方式 | 含义                                           |
  | ---- | ---------------------------------------------- |
  | r    | 只读，文件必须已经存在                         |
  | w    | 只写，如果文件存在则清空，不存在则创建         |
  | a    | 在文件末尾追加数据，不存在则创建               |
  | rb   | 打开一个二进制文件，只读                       |
  | wb   | 打开一个二进制文件，只写                       |
  | ab   | 打开一个二进制文件，追加                       |
  | r+   | 允许读和写，文件必须已创建                     |
  | w+   | 允许读和写，如果文件不存在则创建，已存在则清空 |
  
- 文件读写函数
	- 按字符方式读写
	
	  > int fputc**(**int ch**,** FILE ***** stream**);** //往文件中写入一个字符
	  >
	  > int fgetc**(**FILE ***** stream**);** //从文件中获取一个字符
	  >
	  > int feof**(**FILE ***** stream**);** // 检测是否读取到了文件结尾
	
	- 按行读取函数
	
	  > int fputs**(**const char ***** str**,** FILE ***** stream**);** // 将str写入到文件中，字符串结束符不写入文件。
	  >
	  > char ***** fgets**(**char ***** str**,** int size**,** FILE ***** stream**);** //最多读取size-1大小个字符并保存到str。直到出现换行或者读到文件末尾或者已读了size-1个字符为止，结尾自动补上\0 。
	  
	- 按照块读写文件
	
	  > size_t fwrite**(**const void *****ptr**,** size_t size**,** size_t nmemb**,** FILE *****stream**);** 
	  >
	  > size是块数据的大小，nmemb是块的数量
	
	- 按照格式化读写文件
	
	  > int fprintf**(**FILE ***** stream**,** const char ***** format**,** **...);** //格式化写入文档
	  >
	  > int fscanf**(**FILE ***** stream**,** const char ***** format**,** FILE *****stream);** //格式化
	
	- 随机读写函数
	
	  > int fseek**(**FILE *****stream**,** long offset**,** int whence**);** //文件光标的读写位置
	  >
	  >   SEEK_SET：从文件开头移动offset个字节
	  >
	  >   SEEK_CUR：从当前位置移动offset个字节
	  >
	  >   SEEK_END：从文件末尾移动offset个字节
	  >
	  > void rewind**(**FILE *****stream**);** // 将文件移动光标置首
	  
	- perror(const char * str)  // 打印错误信息
	
	  > error宏 全局变量
	
	- 注意事项
	
	  > feof具有滞后性
	  >
	  >  如果结构体的属性创建在堆区，保存数据到文件中，不要把指针放入到文件中
	
- 文件加密
	
	1. 强转为short
	2. 左移四位
	3. 强制变为负数（按位异或1000 0000 0000 0000）
	4. +0000~1111的随机数
	
- 文件解密

  ​	左移1位去掉最高位的1，右移5位最高位变为0，后四位恢复

























