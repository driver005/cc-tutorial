#include <iostream>

#include "int_array.hxx"

IntArray::IntArray(std::string name) : m_name(name), m_data(new int[10]) {
  std::cout << m_name << "was constructed" << std::endl;
};

IntArray::~IntArray() {
  std::cout << m_name << "was deconstructed" << std::endl;
  delete[] m_data;
}

IntArray::IntArray(const IntArray &rhs) {
  m_name = rhs.m_name + "(copy)";
  std::cout << m_name << "was copy constructed from: " << rhs.m_name
            << std::endl;
  m_data = new int[10];
  for (int i = 0; i < 10; i++) {
    m_data[i] = rhs.m_data[i];
  }
}

IntArray &IntArray::operator=(const IntArray &rhs) {
  if (this != &rhs) {
    delete[] m_data;

    m_name = rhs.m_name + "(copy)";

    std::cout << m_name << "was copy asigned from: " << rhs.m_name << std::endl;

    m_data = new int[10];
    for (int i = 0; i < 10; i++) {
      m_data[i] = rhs.m_data[i];
    }
  }

  return *this;
}

IntArray::IntArray(IntArray &&source) {
  m_name = std::move(source.m_name);
  m_data = source.m_data;
  source.m_data = nullptr;
  std::cout << m_name << " used move constructor" << std::endl;
}

IntArray &IntArray::operator=(IntArray &&source) {
  if (this != &source) {
    m_name = std::move(source.m_name);
    m_data = source.m_data;
    source.m_data = nullptr;
    std::cout << m_name << " used move constructor" << std::endl;
  }

  return *this;
}