#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <vector>

// Pointer
// class array {
// private:
//   int *data;

// public:
//   array();
//   ~array();
//   array(const array &rhs);
//   array &operator=(const array &rhs);
//   void print();
//   void set_data(int index, int value);
// };

class array {
private:
  std::vector<int> data;

public:
  array();
  ~array();
  array(const array &rhs);
  array &operator=(const array &rhs);
  void print() const;
  void set_data(int index, int value);

  // array(const array &rhs) = delete;
};

#endif