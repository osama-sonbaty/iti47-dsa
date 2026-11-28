/*
  - **Bonus Challenge:** Test your MyVector implementation with both primitive
data types (int, double) and user-defined classes such as Customer.
*/

#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Vector {
  int capacity_;
  int size_ = 0;
  T* vector_;

  void Resize() {
    capacity_ *= 2;
    T* new_vector = new T[capacity_];
    for (int i = 0; i < size_; i++) {
      new_vector[i] = vector_[i];
    }
    delete[] vector_;
    vector_ = new_vector;
  }

 public:
  Vector(int capacity = 2) : capacity_(capacity), vector_(new T[capacity]) {}
  ~Vector() { delete[] vector_; }

  void PushBack(const T& val) {
    if (size_ == capacity_) Resize();

    vector_[size_] = val;
    size_++;
  }

  T PopBack() {
    if (size_ == 0) throw logic_error("Vector is empty.");
    return vector_[--size_];
  }

  void Clear() { size_ = 0; }

  T& operator[](int index) {
    if (index < 0 || index >= size_)
      throw out_of_range("Index " + to_string(index) + " out of range.");
    return vector_[index];
  }
};

struct Customer {
  string name;
};

int main() {
  // Note: I generated only the test cases using Claude
  Vector<int> ints;
  for (int i = 1; i <= 5; i++) ints.PushBack(i);
  cout << ints[0] << " " << ints.PopBack() << endl;  // 1 5

  Vector<double> doubles;
  doubles.PushBack(1.5);
  doubles.PushBack(2.5);
  doubles.PushBack(3.5);
  cout << doubles[2] << " " << doubles.PopBack() << endl;  // 3.5 3.5

  Vector<Customer> customers;
  customers.PushBack({"Ali"});
  customers.PushBack({"Sara"});
  customers.PushBack({"Omar"});
  customers[0].name = "Ahmed";
  cout << customers[0].name << " " << customers.PopBack().name
       << endl;  // Ahmed Omar

  customers.Clear();
  try {
    customers[0];
  } catch (const exception& e) {
    cout << e.what() << endl;  // Index 0 out of range.
  }
}
