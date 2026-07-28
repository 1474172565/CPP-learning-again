#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {

  int chapter{0};
  std::cin >> chapter;
  switch (chapter) {

  case 1: {
    std::string real_name = "Biden";
    std::string family_name = "Joe";
    // operator+: 拼接字符串 → 返回新string
    std::string fullname = real_name + family_name;
    // operator+=: 追加字符串 → 修改原string
    fullname += "!";
    // size(): 无参 → 返回字符个数(size_t)
    std::cout << fullname.size() << '\n'
              // empty(): 无参 → 返回是否为空(bool)
              << fullname.empty() << '\n'
              // operator==: 比较两字符串 → 返回bool
              << (fullname == "SHY");
    break;
  }

  case 2: {
    std::string s = "hello";
    try {
      std::cout << '\n'
                // operator[]: 无检查索引访问 → 返回字符引用(越界=未定义行为)
                << s[0] << '\n'
                // front(): 无参 → 返回首字符引用
                << s.front() << '\n'
                // back(): 无参 → 返回尾字符引用
                << s.back() << '\n'
                // at(i): 带检查索引访问 → 返回字符引用(越界抛out_of_range)
                << s.at(99) << '\n'
                << s[99]; // 不会执行(上一行已抛异常)
    } catch (const std::out_of_range &e) {
      // e.what(): 无参 → 返回异常描述字符串(const char*)
      std::cout << "\n EXCEPTION NOTICE：" << e.what() << '\n';
    }
    break;
  }

  case 3: {
    std::string str = "123ssfzcarqa";
    // substr(pos, n): 从pos取n个字符 → 返回子串
    std::string s1 = str.substr(1, 3);
    std::cout << s1 << '\n';                                 // 23s
    // find(sub): 查找子串 → 返回首次出现索引(未找到返回npos)
    std::cout << str.find("fzc") << '\n';                    // 5
    // npos: 静态常量,find失败时的返回值(通常为-1转size_t)
    std::cout << (str.find("adsdwasd") == std::string::npos) // 1
              << '\n';                                       // bool value
    // to_string(num): 数值 → string
    std::string s2 = std::to_string(42);
    // stoi(str): string → int(可带符号,遇非数字停止)
    std::cout << std::stoi("1234567") << '\n'; // 1234567 (int vallue)

    break;
  }

  case 4: {
    std::string s = "asfbthgtGADzsfgxdthbrsezhbdxf";
    // 范围for: 遍历每个字符 → c为char(按值拷贝),可换auto&避免拷贝
    for (auto c : s) {
      std::cout << c << ' ';
    }
    break;
  }
  case 5: {
    std::string s = "JoeBiden";
    // route 1: 索引倒序遍历,size()返回长度,operator[]访问
    for (int i = s.size() - 1; i >= 0; --i) {
      std::cout << s[i];
    }

    std::cout << '\n';

    // route 2: rbegin()/rend()返回反向迭代器 → 用其构造逆序string
    std::string rs(s.rbegin(), s.rend());
    std::cout << rs << '\n';

    // route 3: reverse(begin, end): 原地反转 → 修改原string(需<algorithm>)
    std::reverse(s.begin(), s.end());
    std::cout << s;
    break;
  }
  case 6: {
    std::string s = "hello, world";
    // substr(pos): 从pos取到末尾 → 返回子串
    std::cout << s.substr(7) << '\n';
    break;
  }
  }
}