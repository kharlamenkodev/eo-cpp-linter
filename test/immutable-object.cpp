// RUN: %clang_tidy --load %eo_module --checks='-*,eo-immutable-object' %s -- -std=c++20 | FileCheck %s

class Counter final {
public:
  void add(int delta) { value_ += delta; }
  // CHECK: public method add mutates object state

private:
  int value_ = 0;
  // CHECK: private field value_ is mutable state
};

class Name final {
private:
  const int id_;
};
