#include"Mystring.h"
using namespace std;

int main() {
    // 1. 测试堆指针对象（你原代码的核心场景）
    Mystring* s1 = new Mystring(2, 'h');  // 2个'h' → "hh"
    Mystring s2 = "hello";                // 普通对象 → "hello"
    
    // 指针对象调用+=：先解引用为普通对象，再调用（核心修正）
    (*s1) += " ";                         // 拼接单个空格 → "hh "
    cout << "堆指针对象s1拼接空格后：" << *s1 << endl;

    // 2. 测试输入功能
    Mystring s3;
    cout << "请输入一个字符串：";
    cin >> s3;
    cout << "你输入的字符串s3：" << s3 << endl;

    // 3. 测试+运算符：解引用后调用，接收返回值（避免临时对象销毁）
    Mystring s4 = (*s1) + s2;             // "hh " + "hello" → "hh hello"
    cout << "(*s1) + s2 拼接结果s4：" << s4 << endl;

    // 4. 拓展测试：普通对象的所有运算符
    Mystring s5 = "test";
    s5 += "123";                          // += const char* → "test123"
    s5 += s4;                             // += Mystring对象 → "test123hh hello"
    cout << "普通对象s5多次拼接后：" << s5 << endl;

    Mystring s6 = s5 + "!!!";             // + const char* → 新对象
    cout << "s5 + \"!!!\" 结果s6：" << s6 << endl;

    // 5. 测试赋值重载
    Mystring s7;
    s7 = s6;                              // 赋值Mystring对象
    s7 = "final test";                    // 赋值const char*
    cout << "赋值重载后s7：" << s7 << endl;

    // 关键：堆指针对象手动释放，避免内存泄漏
    delete s1;
    s1 = nullptr;

    cout << "\n所有测试完成！" << endl;
    return 0;
}