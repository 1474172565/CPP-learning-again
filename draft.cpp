#include <iostream>
#include <string>
using namespace std;

// ==================== 顺序栈模板 ====================
template <typename T> class Stack {
private:
  static const int MAX_SIZE = 100;
  int top_idx = -1;
  T arr[MAX_SIZE];

public:
  bool push(const T &e) {
    if (top_idx == MAX_SIZE - 1) {
      cout << "Stack overflow!\n";
      return false;
    }
    arr[++top_idx] = e;
    return true;
  }

  // bool peek(T& out_val) const {
  //     if (top_idx < 0) {
  //         cout << "Stack empty!\n";
  //         return false;
  //     }
  //     out_val = arr[top_idx];
  //     return true;
  // }

  bool pop() {
    if (top_idx < 0) {
      cout << "Stack empty, cannot pop\n";
      return false;
    }
    top_idx--;
    return true;
  }

  bool isEmpty() const { return top_idx == -1; }
};

// ==================== 顺序队列（循环队列版）====================
template <typename T> class Queue {
private:
  static const int MAX_SIZE = 100;
  int front = 0;
  int rear = 0;
  int count = 0; // 当前元素个数
  T arr[MAX_SIZE]{};

public:
  bool enqueue(const T &e) {
    if (count == MAX_SIZE) {
      cout << "Queue overflow!\n";
      return false;
    }
    arr[rear] = e;
    rear = (rear + 1) % MAX_SIZE;
    count++;
    return true;
  }

  bool dequeue(T &out_val) {
    if (count == 0) {
      cout << "Queue empty!\n";
      return false;
    }
    out_val = arr[front];
    front = (front + 1) % MAX_SIZE;
    count--;
    return true;
  }

  bool isEmpty() const { return count == 0; }

  int size() const { return count; }
};

// ==================== 二叉树节点 ====================
template <typename T> struct TreeNode {
  T data;
  TreeNode *left;
  TreeNode *right;
  TreeNode(T val) : data(val), left(nullptr), right(nullptr) {}
};

// ==================== 二叉树类（完整版）====================
template <typename T> class BinaryTree {
private:
  TreeNode<T> *root = nullptr;

  // 递归遍历
  void preOrder(TreeNode<T> *node) const {
    if (!node)
      return;
    cout << node->data << " ";
    preOrder(node->left);
    preOrder(node->right);
  }

  void inOrder(TreeNode<T> *node) const {
    if (!node)
      return;
    inOrder(node->left);
    cout << node->data << " ";
    inOrder(node->right);
  }

  void postOrder(TreeNode<T> *node) const {
    if (!node)
      return;
    postOrder(node->left);
    postOrder(node->right);
    cout << node->data << " ";
  }

  // 层序遍历（使用自定义队列）
  void levelOrder(TreeNode<T> *node) const {
    if (!node)
      return;

    Queue<TreeNode<T> *> q;
    q.enqueue(node);

    while (!q.isEmpty()) {
      TreeNode<T> *current;
      q.dequeue(current);
      cout << current->data << " ";

      if (current->left)
        q.enqueue(current->left);
      if (current->right)
        q.enqueue(current->right);
    }
  }

  // 递归释放内存
  void destroy(TreeNode<T> *&node) {
    if (!node)
      return;
    destroy(node->left);
    destroy(node->right);
    delete node;
    node = nullptr;
  }

  // 获取树的高度
  int getHeight(TreeNode<T> *node) const {
    if (!node)
      return 0;
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
  }

  // 获取节点个数
  int getNodeCount(TreeNode<T> *node) const {
    if (!node)
      return 0;
    return 1 + getNodeCount(node->left) + getNodeCount(node->right);
  }

public:
  BinaryTree() : root(nullptr) {}

  ~BinaryTree() { destroy(root); }

  void setRoot(T val) { root = new TreeNode<T>(val); }

  bool addLeft(TreeNode<T> *parent, T val) {
    if (!parent || parent->left)
      return false;
    parent->left = new TreeNode<T>(val);
    return true;
  }

  bool addRight(TreeNode<T> *parent, T val) {
    if (!parent || parent->right)
      return false;
    parent->right = new TreeNode<T>(val);
    return true;
  }

  // 对外遍历接口
  void preTraverse() const {
    cout << "前序遍历: ";
    preOrder(root);
    cout << endl;
  }

  void inTraverse() const {
    cout << "中序遍历: ";
    inOrder(root);
    cout << endl;
  }

  void postTraverse() const {
    cout << "后序遍历: ";
    postOrder(root);
    cout << endl;
  }

  void levelTraverse() const {
    cout << "层序遍历: ";
    levelOrder(root);
    cout << endl;
  }

  TreeNode<T> *getRoot() { return root; }

  void printInfo() const {
    cout << "树的高度: " << getHeight(root) << endl;
    cout << "节点数量: " << getNodeCount(root) << endl;
  }
};

// ==================== 哈夫曼树节点 ====================
struct HuffmanNode {
  char data; // 字符（内部节点为'\0'）
  int freq;  // 频率
  HuffmanNode *left;
  HuffmanNode *right;

  HuffmanNode(char d, int f)
      : data(d), freq(f), left(nullptr), right(nullptr) {}
  HuffmanNode(int f) : data('\0'), freq(f), left(nullptr), right(nullptr) {}
};

// ==================== 最小堆（优先队列）用于哈夫曼树 ====================
class MinHeap {
private:
  static const int MAX_SIZE = 100;
  HuffmanNode *arr[MAX_SIZE];
  int size;

  void heapify(int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < size && arr[left]->freq < arr[smallest]->freq)
      smallest = left;
    if (right < size && arr[right]->freq < arr[smallest]->freq)
      smallest = right;

    if (smallest != idx) {
      swap(arr[idx], arr[smallest]);
      heapify(smallest);
    }
  }

public:
  MinHeap() : size(0) {}

  void push(HuffmanNode *node) {
    if (size >= MAX_SIZE)
      return;

    int i = size;
    arr[size++] = node;

    // 向上调整
    while (i > 0 && arr[i]->freq < arr[(i - 1) / 2]->freq) {
      swap(arr[i], arr[(i - 1) / 2]);
      i = (i - 1) / 2;
    }
  }

  HuffmanNode *pop() {
    if (size <= 0)
      return nullptr;

    HuffmanNode *root = arr[0];
    arr[0] = arr[--size];
    heapify(0);

    return root;
  }

  int getSize() const { return size; }

  bool isEmpty() const { return size == 0; }
};

// ==================== 哈夫曼树类 ====================
class HuffmanTree {
private:
  HuffmanNode *root;
  string codes[128]; // 存储每个字符的哈夫曼编码

  // 递归生成哈夫曼编码
  void generateCodes(HuffmanNode *node, string code) {
    if (!node)
      return;

    // 叶子节点（存储字符）
    if (node->data != '\0') {
      codes[(unsigned char)node->data] = code;
      return;
    }

    // 左0右1
    generateCodes(node->left, code + "0");
    generateCodes(node->right, code + "1");
  }

  // 递归释放内存
  void destroy(HuffmanNode *node) {
    if (!node)
      return;
    destroy(node->left);
    destroy(node->right);
    delete node;
  }

  // 递归打印哈夫曼树结构
  void printTree(HuffmanNode *node, string indent = "",
                 bool isLeft = true) const {
    if (!node)
      return;

    cout << indent;
    if (indent.length() > 0) {
      cout << (isLeft ? "├── " : "└── ");
    }

    if (node->data != '\0') {
      cout << "'" << node->data << "'(" << node->freq << ")" << endl;
    } else {
      cout << "[" << node->freq << "]" << endl;
    }

    string newIndent =
        indent + (indent.length() > 0 ? (isLeft ? "│   " : "    ") : "");
    printTree(node->left, newIndent, true);
    printTree(node->right, newIndent, false);
  }

  // 获取叶子节点数量
  int getLeafCount(HuffmanNode *node) const {
    if (!node)
      return 0;
    if (node->data != '\0')
      return 1;
    return getLeafCount(node->left) + getLeafCount(node->right);
  }

public:
  HuffmanTree() : root(nullptr) {
    for (int i = 0; i < 128; i++) {
      codes[i] = "";
    }
  }

  ~HuffmanTree() { destroy(root); }

  // 根据字符频率构建哈夫曼树
  void build(char chars[], int freqs[], int n) {
    if (n <= 0) {
      cout << "无效输入！" << endl;
      return;
    }

    MinHeap heap;

    // 创建叶子节点并加入堆
    for (int i = 0; i < n; i++) {
      heap.push(new HuffmanNode(chars[i], freqs[i]));
    }

    // 构建哈夫曼树
    while (heap.getSize() > 1) {
      HuffmanNode *left = heap.pop();
      HuffmanNode *right = heap.pop();

      HuffmanNode *parent = new HuffmanNode(left->freq + right->freq);
      parent->left = left;
      parent->right = right;

      heap.push(parent);
    }

    root = heap.pop();
    cout << "哈夫曼树构建成功！" << endl;

    // 生成编码表
    generateCodes(root, "");
  }

  // 编码字符串
  string encode(const string &text) {
    string result;
    for (char c : text) {
      if (codes[(unsigned char)c].empty()) {
        cout << "错误：字符 '" << c << "' 不在编码表中！" << endl;
        return "";
      }
      result += codes[(unsigned char)c];
    }
    return result;
  }

  // 解码二进制串
  string decode(const string &binaryStr) {
    if (!root) {
      cout << "树为空！" << endl;
      return "";
    }

    string result;
    HuffmanNode *current = root;

    for (char bit : binaryStr) {
      if (bit == '0') {
        current = current->left;
      } else if (bit == '1') {
        current = current->right;
      } else {
        cout << "无效的二进制串！" << endl;
        return "";
      }

      // 到达叶子节点
      if (current->data != '\0') {
        result += current->data;
        current = root;
      }
    }

    return result;
  }

  // 打印哈夫曼树结构
  void printTree() const {
    if (!root) {
      cout << "树为空！" << endl;
      return;
    }
    cout << "\n哈夫曼树结构：" << endl;
    printTree(root);
  }

  // 打印编码表
  void printCodeTable(char chars[], int freqs[], int n) {
    cout << "\n哈夫曼编码表：" << endl;
    cout << "字符\t频率\t编码" << endl;
    cout << "----------------" << endl;
    for (int i = 0; i < n; i++) {
      cout << " '" << chars[i] << "'\t  " << freqs[i] << "\t  "
           << codes[(unsigned char)chars[i]] << endl;
    }
  }

  // 计算压缩率
  double getCompressionRatio(const string &text) {
    int originalBits = text.length() * 8; // 每个字符8位
    string encoded = encode(text);
    int compressedBits = encoded.length();

    if (originalBits == 0)
      return 0;
    return (double)compressedBits / originalBits;
  }
};

// ==================== 主函数测试 ====================
int main() {
  cout << "========== 1. 二叉树测试 ==========" << endl;
  BinaryTree<int> bt;
  bt.setRoot(10);
  auto root = bt.getRoot();
  bt.addLeft(root, 5);
  bt.addRight(root, 15);
  bt.addLeft(root->left, 3);
  bt.addRight(root->left, 7);
  bt.addRight(root->right, 20);

  bt.preTraverse();   // 前序
  bt.inTraverse();    // 中序
  bt.postTraverse();  // 后序
  bt.levelTraverse(); // 层序遍历（新增）
  bt.printInfo();     // 树信息

  cout << "\n========== 2. 哈夫曼树测试 ==========" << endl;

  // 示例1：基本字符串
  char chars1[] = {'A', 'B', 'C', 'D'};
  int freqs1[] = {5, 2, 4, 1};
  int n1 = 4;

  HuffmanTree huffman;
  huffman.build(chars1, freqs1, n1);
  huffman.printTree();
  huffman.printCodeTable(chars1, freqs1, n1);

  string text1 = "ABACABAD";
  string encoded1 = huffman.encode(text1);
  string decoded1 = huffman.decode(encoded1);

  cout << "\n原始字符串: " << text1 << endl;
  cout << "编码结果: " << encoded1 << endl;
  cout << "解码结果: " << decoded1 << endl;
  cout << "压缩率: " << huffman.getCompressionRatio(text1) * 100 << "%" << endl;

  cout << "\n========== 3. 哈夫曼树示例2（带频率）==========" << endl;

  // 示例2：经典例子
  char chars2[] = {'a', 'b', 'c', 'd', 'e', 'f'};
  int freqs2[] = {45, 13, 12, 16, 9, 5};
  int n2 = 6;

  HuffmanTree huffman2;
  huffman2.build(chars2, freqs2, n2);
  huffman2.printTree();
  huffman2.printCodeTable(chars2, freqs2, n2);

  string text2 = "abcde";
  string encoded2 = huffman2.encode(text2);
  string decoded2 = huffman2.decode(encoded2);

  cout << "\n原始字符串: " << text2 << endl;
  cout << "编码结果: " << encoded2 << endl;
  cout << "解码结果: " << decoded2 << endl;

  return 0;
}