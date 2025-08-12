#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <typeinfo>
#include <utility>
#include <vector>

void foo() {
}

void address() {
  int x = 42;
  float y = 72;
  char a = 'a';
  signed char b = 'b';
  unsigned char c = 'c';

  std::cout << "x: " << &x << std::endl;
  std::cout << "sizeof x: " << sizeof(x) << std::endl;
  std::cout << "y: " << &y << std::endl;
  std::cout << "a: " << (void *)&a << std::endl;
  std::cout << "b: " << (void *)&b << std::endl;
  std::cout << "c: " << (void *)&c << std::endl;
  std::cout << "foo: " << (void *)&foo << std::endl;
}

void PassByValue(int arg) {
  arg = 9999;
}

void PassByReference(int &arg) {
  arg = 7777;
}

void PassByValueVec(std::vector<int> arg) {
  arg[0] = 9999;
}

void PassByReferenceVec(std::vector<int> &arg) {
  arg[0] = 7777;
}

void set_val() {
  std::vector<int> arr(1000000);
  // arr.reserve(1000);

  std::fill(std::begin(arr), std::end(arr), 1);

  // PassByValueVec(arr);
  PassByReferenceVec(arr);

  std::vector<int> *px = &arr;

  std::fill(std::begin(*px), std::end(*px), 3);

  PassByReferenceVec(*px);

  std::cout << "arr value: " << (*px)[0] << std::endl;

  int x = 42;
  std::cout << "x value: " << x << std::endl;
  std::cout << "x address: " << &x << std::endl;

  PassByValue(x);
  PassByReference(x);

  std::cout << "x value: " << x << std::endl;
  std::cout << "x address: " << &x << std::endl;
}

void alias() {
  int x = 42;
  int &ref = x;

  std::cout << "x value: " << x << std::endl;
  std::cout << "x address: " << &x << std::endl;
  std::cout << "x typeid: " << typeid(x).name() << std::endl;

  std::cout << "ref value: " << ref << std::endl;
  std::cout << "ref address: " << &ref << std::endl;
  std::cout << "ref typeid: " << typeid(ref).name() << std::endl;
}

void const_var() {
  const int x = 42;
  std::cout << "x: " << x << std::endl;
  std::cout << std::is_const_v<int> << std::endl;
  std::cout << std::is_const_v<const int> << std::endl;
  std::cout << std::is_const<decltype(x)>::value << std::endl;
}

void pointers() {
  int x = 7;
  int *px = &x;
  int *px2 = &x;

  *px = 5;
  *px2 = 2;

  std::cout << "x stores: " << x << std::endl;
  std::cout << "x addr: " << &x << std::endl;
  std::cout << "px stores: " << px << std::endl;
  std::cout << "px addr: " << &px << std::endl;
  std::cout << "px derefernce: " << *px << std::endl;
  std::cout << "px derefernce addr: " << &*px << std::endl;
  std::cout << "px2 stores: " << px2 << std::endl;
  std::cout << "px2 derefernce: " << *px2 << std::endl;
}

void heap() {
  int numberOfStudents = 0;

  std::cout << "How many students in our class?" << std::endl;

  std::cin >> numberOfStudents;

  int *studentids = new int[numberOfStudents];

  for (int i = 0; i < numberOfStudents; i++) {
    studentids[i] = i;
  }

  delete[] studentids;
}

void increment() {
  int array[] = {1, 2, 4, 5, 6, 7};
  int *px = array;

  std::cout << array[0] << std::endl;
  std::cout << "array addr:" << &array[0] << std::endl;
  std::cout << "px is: " << *px << std::endl;
  std::cout << "px addr: " << px << std::endl;
  // Show array offset

  std::cout << *(px + 0) << std::endl;
  std::cout << *(array + 0) << std::endl;
  std::cout << array[0] << std::endl;

  px++;
  std::cout << "px is: " << *px << std::endl;
  std::cout << "px addr: " << px << std::endl;
}

void size_of() {
  int x = 7;
  int *px = &x;
  int array[] = {1, 23, 3, 4, 5, 6};
  int *dynamicallyAlocatedArray = new int[1000];

  std::vector<int> v;
  v.push_back(1);
  v.push_back(1);
  v.push_back(1);
  v.push_back(1);

  std::cout << "x : " << sizeof(x) << std::endl;
  std::cout << "px : " << sizeof(px) << std::endl;
  std::cout << "array : " << sizeof(array) << std::endl;
  std::cout << "dynamicallyAlocatedArray : " << sizeof(dynamicallyAlocatedArray)
            << std::endl;
  std::cout << "v : " << sizeof(v) << std::endl;
}

void PrintVector(const std::vector<int> &arr) {
  for (size_t i = 0; i < arr.size(); i++) {
    std::cout << arr[i] << std::endl;
  }
}

void array_pass() {
  // int array[] = {1, 2, 3, 4, 5};
  std::vector<int> array = {1, 2, 3, 4, 5};

  PrintVector(array);
}

// Dangling Pointer
// int *returnMemory() {
//   int result = 42;
//   return &result;
// }

void pitfalls() {
  // int *px = nullptr;

  // *px = 42; // Error

  int *array = new int[1000];

  delete[] array; // Error if forgoten

  // Dangling Pointer
  // int *pc = returnMemory();

  // std::cout << "*pc : " << *pc << std::endl;

  int *x = new int;
  *x = 42;

  delete x;
  // delete x; // double freed
}

typedef int (*PFintergerOperation)(int, int);

int add(int x, int y) {
  return x + y;
}

int multiply(int x, int y) {
  return x * y;
}

void function_pointer() {
  // function pointer int name(int, int)
  // int (*op)(int, int);
  // PFintergerOperation op;
  std::function<int(int, int)> op;

  op = add;

  std::cout << "operation add: " << op(2, 2) << std::endl;
  std::cout << "operation multiply: " << multiply(2, 2) << std::endl;

  int n;

  std::cout << "1 for add and 2 for multiply?" << std::endl;
  std::cin >> n;

  if (n == 1) {
    op = add;
  } else if (n == 2) {
    op = multiply;
  }

  int x, y;
  std::cout << "now enter your 2 values" << std::endl;
  std::cin >> x;
  std::cin >> y;

  std::cout << "operation: " << op(x, y) << std::endl;
}

void move() {
  std::string myString = "copy construct me";
  std::string myValue;

  std::cout << "myString: " << myString << std::endl;
  std::cout << "myValue: " << myValue << std::endl;

  // Trancfer ownership
  // myValue = std::move(myString);
  myValue = static_cast<std::string &&>(myString);

  std::cout << "myString: " << myString << std::endl;
  std::cout << "myValue: " << myValue << std::endl;
}

void unique_ptr() {
  int *array = new int[100];

  for (int i = 0; i < 100; i++) {
    array[i] = i;
  }

  int *ptr = array;

  std::cout << "*ptr: " << *ptr << std::endl;

  int *ptr2 = ptr;

  std::cout << "*ptr2: " << *ptr2 << std::endl;

  delete[] array;
}

class UDT {
public:
  UDT() {
    std::cout << "UDT Created" << std::endl;
  }

  ~UDT() {
    std::cout << "UDT Destroyed" << std::endl;
  }
};

void smart_pointer() {
  std::unique_ptr<UDT> mike = std::unique_ptr<UDT>(new UDT);

  // 2 ways
  // std::unique_ptr<UDT[]> mike_array = std::unique_ptr<UDT[]>(new UDT[10]);
  std::unique_ptr<UDT[]> mike_array = std::make_unique<UDT[]>(2);

  std::weak_ptr<UDT> ptr3;
  {
    std::shared_ptr<UDT> ptr1 = std::make_shared<UDT>();
    {
      std::shared_ptr<UDT> ptr2 = ptr1;
      ptr3 = ptr1;

      std::cout << "(inside scope) use count = " << ptr2.use_count()
                << std::endl;
    }

    std::cout << "use count = " << ptr1.use_count() << std::endl;
  }
  std::cout << "is weak pointer expired = " << ptr3.expired() << std::endl;
  std::cout << "here we should see the destruction of UDT" << std::endl;
}

int main() {
  smart_pointer();

  return 0;
}