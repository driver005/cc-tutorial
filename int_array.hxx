#ifndef INT_ARRAY_HXX
#define INT_ARRAY_HXX

#include <string>

class IntArray {
public:
  IntArray(std::string name);
  ~IntArray();
  // Copy
  IntArray(const IntArray &rhs);
  IntArray &operator=(const IntArray &rhs);
  // Move
  IntArray(IntArray &&source);
  IntArray &operator=(IntArray &&source);

private:
  std::string m_name;
  int *m_data;
};

#endif