// RUN: %clang_tidy --load %eo_module --checks='-*,eo-contracts' %s -- -std=c++20 | FileCheck %s

class Port {
public:
  virtual void send() = 0;
};

class Socket final : public Port {
public:
  void send() override {}
  void reconnect() {}
  // CHECK: public method reconnect is not declared by an inherited contract
};
