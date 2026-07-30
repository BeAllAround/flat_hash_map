
#include <iostream>

#include <vector>

#include "flat_hash_map.hpp"

class S {
  public:
  int* i_ptr { nullptr };

  S() {
    std::cout << "S()" << std::endl;
  }

  S(int i) {
    std::cout << "S(int)" << std::endl;
    i_ptr = new int(i);
  }

  S(const S& other) {
    std::cout << "S(const S&)" << std::endl;
    i_ptr = new int(*other.i_ptr);
  }

  // NOTE: std::vector will invoke the copy constructor during reallocation, but only if the element's move constructor is not marked noexcept
  S(S&& other) noexcept 
  {
    std::cout << "S(S&&)" << std::endl;
    i_ptr = other.i_ptr;
    other.i_ptr = nullptr;
  }


  S& operator=(const S& other) {
    std::cout << "S&operator=(const S&)" << std::endl;
    if(i_ptr != nullptr) {
      delete i_ptr;
    }
    i_ptr = new int(*other.i_ptr);
    return *this;
  }


  S& operator=(S&& other) {
    std::cout << "S&operator=(S&&)" << std::endl;
    if(i_ptr != nullptr) {
      delete i_ptr;
    }
    i_ptr = other.i_ptr;
    other.i_ptr = nullptr;
    return *this;
  }

  ~S() {
    std::cout << "~S()" << std::endl;

    if(i_ptr != nullptr) { // The delete below already does this check, effectively
      delete i_ptr;
      i_ptr = nullptr;
    }

  }
};


// Very interesting guarding technique if anything throws! https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/bits/vector.tcc#L612

int main() {
  /*
  
  {
    std::vector<S> v;

    v.reserve(10);


    for(size_t i = 0; i < 12; i++) {
      v.push_back(S(i));
      // NOTE: Just like the emplace_back of the ska::flat_hash_map, the emplace_back invokes: "S(S&&), ~S()" internally as the move operation opon each reallocation cycle
    }

  }
  */

  {
    ska::flat_hash_map<int, S> h;

    h.reserve(10);
    // The S(S&&), ~S() for each item during the reallocation. See the comments in the flat_hash_map.hpp, void rehash(size_t)

    for(size_t i = 0; i < 20; i++) {
      h[i] = S(i);
    }

  }

  return 0;
}

