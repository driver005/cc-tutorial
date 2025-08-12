#include <iostream>

#include "array.hxx"

// array::array() {
//   std::cout << "constructor" << std::endl;
//   data = new int[10];
//   std::fill(data, data + 10, 1);
// }

// array::~array() {
//   delete[] data;
// }

// // array myNewArray = someExistingArray;
// array::array(const array &rhs) {
//   std::cout << "copy constructor" << std::endl;
//   data = new int[10];
//   for (int i = 0; i < 10; i++) {
//     data[i] = rhs.data[i];
//   }
// }

// // myArray2 = myArray1;
// array &array::operator=(const array &rhs) {
//   std::cout << "copy assiment constructor" << std::endl;

//   if (&rhs == this) {
//     return *this;
//   }

//   if (data != nullptr) {
//     delete[] data;
//   }

//   data = new int[10];
//   for (int i = 0; i < 10; i++) {
//     data[i] = rhs.data[i];
//   }

//   return *this;
// }

// void array::print() {
//   for (int i = 0; i < 10; ++i) {
//     std::cout << data[i] << " ";
//   }
//   std::cout << "\n";
// }

// void array::set_data(int index, int value) {
//   data[index] = value;
// }

array::array() {
  std::cout << "constructor" << std::endl;
  for (int i = 0; i < 10; i++) {
    data.push_back(i);
  }
}

array::~array() {
}

// array myNewArray = someExistingArray;
array::array(const array &rhs) {
  std::cout << "copy constructor" << std::endl;
  for (size_t i = 0; i < rhs.data.size(); i++) {
    data.push_back(rhs.data[i]);
  }
}

// myArray2 = myArray1;
array &array::operator=(const array &rhs) {
  std::cout << "copy assiment constructor" << std::endl;

  if (&rhs == this) {
    return *this;
  }

  data.clear();
  for (size_t i = 0; i < rhs.data.size(); i++) {
    data.push_back(rhs.data[i]);
  }

  return *this;
}

void array::print() const {
  for (size_t i = 0; i < data.size(); ++i) {
    std::cout << data[i] << " ";
  }
  std::cout << "\n";
}

void array::set_data(int index, int value) {
  data[index] = value;
}