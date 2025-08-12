#include "student.hxx"

#include <iostream>

Student::Student(std::string name) : name(name) {
  std::cout << "constructor" << std::endl;
}

Student::~Student() {
  std::cout << "deconstructor" << std::endl;
}

void Student::print_name() {
  std::cout << "Students name is: " << name << std::endl;
}