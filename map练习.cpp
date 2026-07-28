// std::map 与 std::unordered_map 练习 | key → value associative lookup container

#include <iostream>     // 输入输出 | input/output stream
#include <map>          // std::map（有序键值对）| ordered key-value pairs
#include <string>       // std::string | string class

int main() {
  int chapter{0};
  std::cin >> chapter;
  switch (chapter) {

  case 1: {
    // 基础API: insert/read、存在性测试(count)、删除(erase)、大小(size)
    // Basic API: insert/read, existence test (count), deletion (erase), size
    std::map<std::string, int> people_ages;                              // map<string,int>: key→value 关联容器 | associative container
    people_ages["alice"] = 30;                                           // operator[]: 写入/覆盖 | writes or overwrites
    people_ages["bob"] = 25;

    std::cout << people_ages["alice"] << '\n';                           // 30
    // count(key): key存在? → 1(存在)或0(不存在) | key exists? → 1 or 0
    std::cout << people_ages.count("carrot") << '\n';                    // 0
    people_ages.erase("bob");                                            // erase(key): 删除key → 无返回值 | removes key → no return
    std::cout << people_ages.count("bob") << '\n';                       // 0
    std::cout << people_ages.size() << '\n';                             // 1
    break;
  }

  case 2: {
    // operator[] 的陷阱: 访问不存在的key会插入默认值(得而复失的副作用)
    // operator[] surprise: missing key → inserts default, then returns it
    std::map<std::string, int> counts;
    // counts["apple"]: key不存在 → 插入{key, 0}(int默认值) → 返回引用 → ++
    // absent → inserted as 0 → returned as ref → incremented to 1
    std::cout << counts["apple"]++;                                      // 0（后置++返回旧值，但map中已是1）| postfix++ returns old value, map already has 1

    // 存在性检查: count vs find | existence check: count vs find
    std::map<std::string, int> ages;
    if (ages.count("carol")) {                                           // route 1: count → 0/1，简洁直观 | count → 0/1, simple and intuitive
      // exists?
    }
    // route 2: find → 返回迭代器(找到→指向元素，未找到→end())，可同时访问value
    // route 2: find → returns iterator (found→element, not found→end()), can access value too
    auto it = ages.find("carol");                                        // find(key): 查找 → 迭代器 | search → iterator
    if (it != ages.end()) {
      // it->first = key, it->second = value
      std::cout << it->second;                                           // 不执行(未找到carol) | not executed (carol not found)
    }
    break;
  }

  case 3: {
    // 迭代与排序超能力: std::map按键排序遍历，std::unordered_map无序
    // Iteration & ordering: std::map iterates in sorted key order (guaranteed)
    std::map<std::string, int> counts;                                   // map<string,int>: 按key字典序存储 | stored in key lexicographic order
    counts["adwasdw"] = 230;
    counts["abcdafd"] = 3201;
    counts["aaxccdv"] = 5612;

    // 遍历输出按key字母序排列(保证)，适用于有序输出场景
    // iterates in sorted key order — alphabetic, guaranteed by std::map
    for (const auto &kv : counts) {
      // kv.first: key, kv.second: value
      std::cout << kv.first << ": " << kv.second << '\n';                // aaxccdv: 5612 / abcdafd: 3201 / adwasdw: 230
    }
    /* 选用原则 | Rule of thumb:
       - 需要有序输出 → std::map（按键排序遍历）| ordered output → std::map
       - 纯速度、不关心顺序 → std::unordered_map（哈希，无序遍历）| pure speed, order irrelevant → std::unordered_map
    */
    break;
  }

  case 4: {
    // 统计不同单词出现次数: map的key集天然去重 → 计数惯用法
    // Count distinct words: map's key-set is a set → counting idiom
    std::map<std::string, int> seen;                                     // seen: 单词→出现次数 | word → occurrence count
    std::string str;
    std::cout << "输入单词，用空格/换行分隔，Ctrl+Z(Windows)或Ctrl+D(Linux/Mac)结束: \n";
    std::cout << "Enter words separated by space/newline, Ctrl+Z(Win) or Ctrl+D(Linux/Mac) to stop:\n";
    while (std::cin >> str) {
      seen[str]++;                                                       // 计数惯用法: 存在则+1，不存在则插入0然后+1 | counting idiom: +1 if exists, insert 0 then +1 if not
    }
    // 遍历输出每个单词的出现次数（按key字母序）
    // Output each word and its occurrence count (in key alphabetical order)
    std::cout << '\n';
    for (const auto &kv : seen) {
      // kv.first: 单词, kv.second: 出现次数 | word, occurrence count
      std::cout << kv.first << ": " << kv.second << '\n';
    }
    break;
  }

  }
  return 0;
}