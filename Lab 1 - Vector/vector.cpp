/*
### Day1 - Dynamic Array:
#### 1- Implement Your Own Vector Class in C++
- Your implementation must satisfy the following requirements:
  - Implement dynamic memory allocation using new and delete[].
  - Implement automatic capacity doubling (2 → 4 → 8 → 16).
  - Implement dynamic resizing by allocating new memory and copying existing
elements.
  - Overload operator[] to access and modify elements using indexing.
  - Implement push_back() to add new elements and handle capacity expansion.
  - Implement pop_back() to remove the last element.
  - Implement clear() to remove all elements while keeping allocated capacity.
  - **Bonus Challenge:** Test your MyVector implementation with both primitive
data types (int, double) and user-defined classes such as Customer.
*/

#include <iostream>
#include <string>
using namespace std;

class Vector {
  int capacity_;
  int size_ = 0;
  int* vector_;

  void Resize() {
    capacity_ *= 2;
    int* new_vector = new int[capacity_];
    for (int i = 0; i < size_; i++) {
      new_vector[i] = vector_[i];
    }
    delete[] vector_;
    vector_ = new_vector;
  }

 public:
  Vector(int capacity = 2) : capacity_(capacity), vector_(new int[capacity]) {}
  ~Vector() { delete[] vector_; }

  void PushBack(int val) {
    if (size_ == capacity_) Resize();

    vector_[size_] = val;
    size_++;
  }

  int PopBack() {
    if (size_ == 0) throw logic_error("Vector is empty.");
    return vector_[--size_];
  }

  void Clear() { size_ = 0; }

  int& operator[](int index) {
    if (index < 0 || index >= size_)
      throw out_of_range("Index " + to_string(index) + " out of range.");
    return vector_[index];
  }
};

int main() {
  // Note:  I generated only the test cases using Claude
  Vector v;
  for (int i = 1; i <= 5; i++) v.PushBack(i * 10);  // resizes 2 -> 4 -> 8

  cout << v[0] << " " << v[4] << endl;  // 10 50
  v[0] = 99;
  cout << v[0] << endl;         // 99
  cout << v.PopBack() << endl;  // 50

  try {
    v[10];
  } catch (const exception& e) {
    cout << e.what() << endl;  // Index 10 out of range.
  }

  v.Clear();
  try {
    v.PopBack();
  } catch (const exception& e) {
    cout << e.what() << endl;  // Vector is empty.
  }
}
