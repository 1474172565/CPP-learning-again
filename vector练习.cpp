#include <iostream>
#include <vector>

// Default_argument: a必传,b有默认值0 → 打印a与b(制表符分隔) | a required, b defaults 0 → prints a and b tab-separated
void Default_argument(int a, int b = 0) { std::cout << a << '\t' << b; }

int main() {

  int x{};
  std::cin >> x;
  switch (x) {
  case 1: {
    // 默认参数演示 | default argument demo
    Default_argument(1);                                                 // 只传a,b用默认值0 | only a passed, b uses default 0
    std::cout << '\n';                                                   // 1	0
    Default_argument(1, 2);                                              // 传a和b,覆盖默认值 | both passed, b overrides default
    std::cout << '\n';                                                   // 1	2
    break;
  }

  case 2: {

    // ========== CREATING AND GROWING ==========

    // vector<int>: 模板参数int指定元素类型 → 空vector | template arg int → empty vector of ints
    std::vector<int> v;                                                  // empty
    /* Note: <int> is a template argument; a 2-d vector would be
       std::vector<std::vector<int>> — a vector whose elements are vectors. */

    // push_back(x): 在末尾追加元素x → 无返回值(vector增长) | appends x to end → no return, vector grows
    v.push_back(10);
    v.push_back(20);

    // 列表初始化: {1,2,3} → 含3个元素的vector | list-init → vector with 3 elements
    std::vector<int> nums = {1, 2, 3};                                   // literal init

    // vector(count, value): count个value → 定长填充vector | count copies of value → fixed-size filled vector
    std::vector<int> zeros(5, 0);                                        // five zeros — (count, value)

    // size(): 无参 → 元素个数(size_t) | no param → element count (size_t)
    std::cout << v.size() << '\n'                                        // 2
    // empty(): 无参 → vector为空返回true(bool) | no param → true if empty (bool)
              << v.empty() << '\n'                                       // 0 (false — v has 2 elements)
    // back(): 无参 → 最后一个元素的引用 | no param → reference to last element
              << v.back() << '\n';                                       // 20

    // pop_back(): 无参 → 移除最后一个元素(无返回值) | no param → removes last, no return
    v.pop_back();                                                        // remove last — v now: {10}

    // push_back vs emplace_back: | push_back copies/moves an existing object;
    //   push_back: 传入已构造对象,可能触发拷贝 | emplace_back constructs in-place, avoids temporaries (more efficient)
    //   emplace_back: 直接在vector末尾原地构造,避免临时对象(更高效)
    v.push_back(123123);
    v.emplace_back(123);                                                 // v now: {10, 123123, 123}

    // ========== ACCESS: THE TWO DOORS ==========

    // route 1: operator[] — 无检查索引访问 → 元素引用(越界=未定义行为) | unchecked → reference, UB if out-of-bounds
    std::cout << "Directly access the third element of vector:"
              << v[2] << '\n';                                           // 123 (fast, UNCHECKED)

    // route 2: at(i) — 带检查索引访问 → 元素引用(越界抛std::out_of_range) | checked → reference, throws on OOB
    std::cout << v.at(2) << '\n';                                        // 123 (checked — loudly fails)

    // ========== ITERATION ==========

    // route 1: const auto& — 只读遍历(推荐默认方式) | read-only traversal (recommended default)
    for (const auto &x : v) {
      std::cout << x << ' ';                                             // 10 123123 123
    }                                                                    // read — the default
    std::cout << '\n';

    // route 2: auto& — 可修改遍历 | modify-in-place traversal
    for (auto &x : v) {
      x *= 2;
    }                                                                    // modify in place — v now: {20, 246246, 246}
    std::cout << v[0] << ' ' << v[1] << '\n';                            // 20 246246

    // route 3: 索引遍历 — 需要索引时使用 | index-based — when the index matters
    for (size_t i = 0; i < v.size(); ++i) {
      std::cout << v[i] << ' ';                                          // 20 246246 246
    }                                                                    // when the index matters
    std::cout << '\n';

    // ========== PASSING VECTORS: THE REFERENCE'S PAYOFF ==========

    /* const&讨论:
       sum(const std::vector<int>& v) — 传参用const&有两大好处:

       1. &(引用): 避免整个vector的拷贝。
          若函数按值传参 sum(vector<int> v),调用时会完整拷贝vector的所有元素。
          百万元素的vector意味着拷贝100万个int(约4MB);而用&只传地址(8字节),
          时间复杂度从O(n)降为O(1),内存开销几乎为零。

       2. const: 承诺函数体内不修改原数据。
          编译器会强制检查,试图在函数内修改v会直接编译报错。
          调用者看到const&签名就知道:"这个函数只会读我的数据,不会改它"。
          这种"契约"让代码意图清晰,也避免了意外的副作用。

       对比:
        - vector<int> v      (按值)     → 完整拷贝,开销大,可修改副本
        - vector<int>& v     (仅引用)   → 零拷贝,可修改原数据
        - const vector<int>& v(const&)  → 零拷贝+只读保证 ← 最佳默认选择  */

    // sum: const&传参 → 返回元素总和(long long) | 只读遍历,无拷贝 | const& pass → total sum, read-only no-copy
    auto sum = [](const std::vector<int>& v) -> long long {
      long long total = 0;
      for (int x : v) { total += x; }
      return total;
    };

    std::cout << "Sum of v: " << sum(v) << '\n';                         // Sum of v: 246512

    break;
  }
  }

  return 0;
}