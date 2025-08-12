// #include "mymath.hxx"
// #include "student.hxx"
// #include "array.hxx"
#include "int_array.hxx"

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

void header_file() {
  // std::cout << add(7, 2) << std::endl;
}

void students() {
  // Student *mike = new Student("mike");

  // mike->print_name();

  // delete mike;

  // Student test("test");

  // test.print_name();
}

class Vector3 {
public:
  float x, y, z;
};

// // pass by value!!!(copy Constructor)
// // void printAnArray(array a) {
// //   a.print();
// // }

// // pass by ref!!!(no copy Constructor)
// void printAnArray(const array &a) {
//   a.print();
// }

// void copy_con() {
//   std::string mike = "mike";
//   std::string mike2 = mike;

//   mike = "test";

//   std::cout << mike << std::endl;
//   std::cout << mike2 << std::endl;

//   Vector3 myvector;
//   myvector.x = 1.0f;
//   myvector.y = 1.0f;
//   myvector.z = 1.0f;

//   Vector3 myvector2;    // constructor!!!
//   myvector2 = myvector; // copy-assigment operator

//   std::cout << myvector2.x << "," << myvector2.y << "," << myvector2.z
//             << std::endl;

//   array myArray;

//   myArray.set_data(0, 10);
//   myArray.set_data(1, 77);
//   myArray.set_data(2, 77);
//   printAnArray(myArray);

//   array myArray2;
//   myArray2 = myArray;
//   printAnArray(myArray2);
// }

class Vector3f {
public:
  float x, y, z;

public:
  // Rule of thum
  Vector3f() : x(1.0f), y(2.0f), z(3.0f) {
  }

  Vector3f operator+(const Vector3f &rhs) const {
    Vector3f result;
    result.x = x + rhs.x;
    result.y = y + rhs.y;
    result.z = z + rhs.z;

    return result;
  }

  Vector3f &operator++() {
    x = x + 1;
    y = y + 1;
    z = z + 1;

    return *this;
  }

  bool operator==(const Vector3f &rhs) const {
    if (x == rhs.x && y == rhs.y && z == rhs.z) {
      return true;
    }

    return false;
  }
};

std::ostream &operator<<(std::ostream &os, const Vector3f &obj) {
  os << obj.x << "," << obj.z << "," << obj.z << std::endl;

  return os;
}

void operator_overloading() {
  Vector3f myVector;
  Vector3f myVector2;
  myVector2.x = 1.0f;
  myVector2.y = 1.0f;
  myVector2.z = 1.0f;

  Vector3f result;
  result = myVector2 + myVector;

  ++result;

  std::cout << "overloded:" << result;
  std::cout << "comperison:" << (myVector == myVector2) << std::endl;
}

class Collection {
private:
  int *data;

public:
  Collection() {
    data = new int[10];
  }

  ~Collection() {
    delete[] data;
  }

  int &operator[](std::size_t idx) {
    return data[idx];
  }

  const int &operator[](std::size_t idx) const {
    return data[idx];
  }
};

void raii() {
  Collection myCollection;
  myCollection[0] = 7;
  myCollection[1] = 7;

  std::cout << myCollection[0] << std::endl;
}

IntArray foo() {
  IntArray result("foo() created array");
  return result;
}

void rule_of_five() {
  // IntArray array2 = foo();

  std::vector<IntArray> myArrays;
  myArrays.reserve(10);
  for (int i = 0; i < 10; i++) {
    IntArray temp(std::to_string(i));
    myArrays.push_back(std::move(temp));
  }
}

class PrivateSecurityInfo {
  friend class UserDefinedType;

private:
  int passcode;
};

class UserDefinedType {
public:
  friend void PrintPrivateMemebrOfUDT(UserDefinedType u);

  UserDefinedType() : privateMember(0) {
    m_info.passcode = 0;
  }

private:
  int privateMember;
  PrivateSecurityInfo m_info;
};

void PrintPrivateMemebrOfUDT(UserDefinedType u) {
  std::cout << "m_privateMemberVariable" << u.privateMember << std::endl;
}

class udt {
public:
  explicit udt(int);

private:
  int m_variable;
};

udt::udt(int i) {
  m_variable = i;

  std::cout << "m_variables: " << m_variable << std::endl;
}

void explictit_safer() {
  udt u1{500};
}

class Dog {
public:
  Dog() {
  }
  void Bark() {
    std::cout << "bark!" << std::endl;
  }

  void Walk() {
    x += 1;
    y += 1;
  }

private:
  float x, y;
};

class Golden : public Dog {
public:
  void retrieve() {
    std::cout << "retrieving a stick\n";
  }
};
class Husky : public Dog {};

void inheritance() {
  Golden dog;
  dog.Bark();
  dog.retrieve();
  dog.Walk();

  Husky husky;
  husky.Bark();
}

class TopLevel {
public:
  TopLevel(std::string name) {
    std::cout << "TopLevel(name) constructed" << std::endl;
  }

  ~TopLevel() {
    std::cout << "TopLevel deconstructed" << std::endl;
  }
};

class Base : public TopLevel {
public:
  Base() : TopLevel("arg") {
    std::cout << "Base constructed" << std::endl;
    basedata = new int[10];
  }

  Base(std::string name) : TopLevel(name), m_name(name) {
    std::cout << "Base(name) constructed" << std::endl;
    basedata = new int[10];
  }

  virtual ~Base() {
    std::cout << "Base deconstructed" << std::endl;
    delete[] basedata;
  }

  virtual void MemberFunc() {
    std::cout << "Base::MemberFunc()" << std::endl;
  }

public:
  int m_base_public;

protected:
  int m_base_protected;

private:
  int *basedata;
  int m_base_private;
  std::string m_name;
};

//              Outside!!!!
class Derived : public Base {
public:
  Derived() : Base("default") {
    std::cout << "Derived constructed" << std::endl;

    m_base_public = 123;
    m_base_protected = 123;
  }

  // Not nessary(virtual)
  virtual ~Derived() {
    std::cout << "Derived deconstructed" << std::endl;
  }

  // Not nessary(virtual)
  virtual void MemberFunc() override {
    std::cout << "Derived::MemberFunc()" << std::endl;
  }
};

void access() {
  Base *instance = new Derived;

  instance->Base::MemberFunc();
  instance->MemberFunc();

  delete instance;

  instance = new Base;

  // Error !! instance->Derived::MemberFunc();
  instance->MemberFunc();

  delete instance;

  // d.m_base_public = 777;
}

// Interface
class IRender {
public:
  virtual void Draw() = 0;
  virtual void Update() = 0;
  IRender() = default;
  virtual ~IRender() = default;
};

class OpenGl : public IRender {
public:
  void Draw() override {
    std::cout << "OpenGL::Draw" << std::endl;
  }

  void Update() override {
    std::cout << "OpenGL::Update" << std::endl;
  }
};

class Vulkan : public IRender {
public:
  void Draw() override {
    std::cout << "Vulkan::Draw" << std::endl;
  }

  void Update() override {
    std::cout << "Vulkan::Update" << std::endl;
  }
};

void interfaces() {
  IRender *myRenderer = new OpenGl;
  myRenderer->Update();
  myRenderer->Draw();

  delete myRenderer;
}

class UDTC {
private:
  int m_size;

public:
  UDTC();
  ~UDTC();
  UDTC(const UDTC &rhs);
  void SetValue(int newValue);
  int GetValue() const;
  void ComputeValue();
};

UDTC::UDTC() {
}

UDTC::~UDTC() {
}

UDTC::UDTC(const UDTC &rhs) {
}

void UDTC::SetValue(int newValue) {
  m_size = newValue;
}

int UDTC::GetValue() const {
  // ComputeValue();
  return m_size;
}

void UDTC::ComputeValue() {
  m_size = 10;
}

void const_correct() {
  UDTC u;
  u.SetValue(100);
  std::cout << u.GetValue() << std::endl;
}

struct UDTI {
  //()
  UDTI(int a, int, int c) {
    std::cout << "constructor with 3 parms\n";
  }

  //{}
  UDTI(std::initializer_list<int> data) : m_data(data) {
    std::cout << "initilaizer_list constructor\n";
    m_data = data;
  }
  ~UDTI() {
  }

  void PrintData() {
    for (auto &e : m_data) {
      std::cout << e << ",";
    }
    std::cout << std::endl;
  }

private:
  std::initializer_list<int> m_data;
};

void parentecess_or_barces() {
  int a = 4.2;
  int b(4.2);
  // Error: Narrowing not allowed int c{4.2};

  // std::vector<int> v{};
  // Error: std::vector<int> v();
  std::vector<int> v(10, 1);
  for (auto &i : v) {
    std::cout << i << "\n";
  }

  UDTI u{1, 2, 3, 4, 5, 6, 7, 8};
  u.PrintData();
}

struct Point2D {
  int x, y;

  Point2D() : x(2), y(10) {
  }
  ~Point2D() {
  }
};

class Caracter {
public:
  Caracter(Point2D *ref) : ref_home(ref) {
  }
  ~Caracter() {
  }

  void printPoint() {
    std::cout << ref_home->x << ", " << ref_home->y << std::endl;
  }

private:
  Point2D m_position;
  Point2D m_direction;
  Point2D *ref_home;
};

void composition() {
  Point2D *somePoint = new Point2D;
  Caracter me{somePoint};
  me.printPoint();
  delete somePoint;
}

struct Entity {
  int x{4}, y{5};
};

struct Warrior : virtual public Entity {
  int power{10};
};

struct Goblin : virtual public Entity {
  int power{7};
};

struct Test : public Entity {
  int power{7};
};

struct Player : public Goblin, public Warrior {};

void virtual_inheritance() {
  Player me;
  Entity t;
  Goblin t2;
  Warrior t3;
  Test t4;
  // std::cout << me.Warrior::x << std::endl;
  // std::cout << me.Warrior::y << std::endl;
  std::cout << me.x << std::endl;
  std::cout << sizeof(me) << std::endl;
  std::cout << sizeof(t) << std::endl;
  std::cout << sizeof(t2) << std::endl;
  std::cout << sizeof(t3) << std::endl;
  std::cout << sizeof(t4) << std::endl;
}

int main() {
  virtual_inheritance();

  return 0;
}