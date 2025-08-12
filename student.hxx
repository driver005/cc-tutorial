
#ifndef STUDENT_HXX
#define STUDENT_HXX

#include <string>

class Student {
public:
  Student(std::string name);
  ~Student();
  void print_name();

private:
  std::string name;
};

#endif