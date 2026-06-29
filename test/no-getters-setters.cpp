// RUN: %clang_tidy --load %eo_module --checks='-*,eo-no-getters-setters' --config='{CheckOptions: [{key: eo-no-getters-setters.TreatIsAsGetter, value: true}]}' %s -- -std=c++20 | FileCheck %s

class Wallet final {
public:
  int getCents() const { return cents_; }
  // CHECK: public method getCents exposes an object as data

  bool isEmpty() const { return cents_ == 0; }
  // CHECK: public method isEmpty exposes an object as data

  void rename(int cents) { cents_ = cents; }
  // CHECK: public mutating method rename behaves like a setter

private:
  int cents_ = 0;
};
