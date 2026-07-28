#include <iomanip>
#include <iostream>

int main() {

  int chapter{0};
  std::cin >> chapter;
  switch (chapter) {

  case 1: {
    double x{2.0 / 3.0};
    // 默认输出: 自动选择格式
    std::cout << x << '\n'; // 0.666667
    // fixed: 固定小数点表示(粘性) | setprecision(n): 控制小数点后位数(粘性)
    std::cout << std::fixed << std::setprecision(2) << x << '\n'; // 0.67
    // 粘性演示: fixed+setprecision设定后持续生效
    std::cout << 3.14159 << ' ' << 2.5 << '\n';
    /* Note: fixed and setprecision are sticky — set once,
       they apply to every later float on that stream. */
    break;
  }

  case 2: {
    // setw(n): 设置输出宽度(非粘性,仅对下一个输出有效) → 默认右对齐
    std::cout << std::setw(8) << 42 << "|\n";               //       42|
    // left: 左对齐(粘性)
    std::cout << std::left << std::setw(8) << 42 << "|\n";  // 42      |
    // setfill(c): 设置填充字符(粘性,配合setw使用)
    std::cout << std::setfill('0') << std::setw(6) << 42 << "\n"; // 000042
    break;
  }
  }

  return 0;
}