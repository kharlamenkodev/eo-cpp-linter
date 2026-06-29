// RUN: %clang_tidy --load %eo_module --checks='-*,eo-no-static-behavior' %s -- -std=c++20 | FileCheck %s

class TaxMath {
public:
  static int vat(int cents) { return cents / 5; }
  // CHECK-DAG: public static method vat is procedural behavior
};
// CHECK-DAG: class TaxMath contains only static behavior

class TypeTags {
public:
  enum Kind { Good };
  static constexpr int version = 1;
};
