// RUN: %clang_tidy --load %eo_module --checks='-*,eo-final-or-abstract' %s -- -std=c++20 | FileCheck %s

class Open {
};
// CHECK: concrete class Open is neither final nor abstract

class Closed final {
};

class Contract {
public:
  virtual void act() = 0;
};
