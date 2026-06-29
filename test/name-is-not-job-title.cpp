// RUN: %clang_tidy --load %eo_module --checks='-*,eo-name-is-not-job-title' %s -- -std=c++20 | FileCheck %s

class PaymentManager {
};
// CHECK: class name PaymentManager ends with job-title suffix Manager

class Amount final {
};
