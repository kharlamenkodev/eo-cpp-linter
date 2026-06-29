class PaymentManager {
public:
  static int tax(int cents) { return cents / 5; }
  int getCents() const { return cents_; }
  void setCents(int cents) { cents_ = cents; }

private:
  int cents_ = 0;
};
