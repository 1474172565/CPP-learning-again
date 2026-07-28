#include <iostream>

template <typename T> class Stack {
private:
  static const int MAX_SIZE = 100;
  int top_i = -1;
  T arr[MAX_SIZE];

public:
  bool push(const T &e) {
    if (top_i == MAX_SIZE - 1) {
      std::cout << "stack overflow! \n";
      return false;
    }

    arr[++top_i] = e;
    return true;
  }

  bool peek(T &another) const {
    if (top_i <= -1) {
      std::cout << "stack empty ! \n";
      return false;
    }
    std::cout << arr[top_i];

    return true;
  }

  bool pop() {
    if (top_i < 0) {
      std::cout << "Stack empty , cannot pop \n";
      return false;
    }

    arr[top_i] = 0;
    --top_i;
    return true;
  }
};

template <typename T> class Queue {
private:
  static const int MAX_SIZE = 100;
  int front = 0;
  int rear = 0;
  int count = 0; // the amount of element corrently retored;
  T arr[MAX_SIZE]{};

public:
  bool enqueue(const T &e) {
    if (count == MAX_SIZE) { // 防止发生“碰撞”。
      std::cout << "QUEUE OVERFLOW\n";
      return false;
    }

    arr[rear] = e;
    rear = (rear + 1) % MAX_SIZE; // this step makes the queue more powerful
    ++count;
    return true;
  }

  bool dequeue(T &out_val) {
    if (count == 0) {
      std::cout << "Queue empty!\n";
      return false;
    }

    out_val = arr[front];
    front = (front += 1) % MAX_SIZE;
    --count;
    return true;
  }

  bool isEmpty() const { return count == 0; }

  int size() const { return count; }
};
