class Taxed {
public:
  virtual int total() const = 0;
  virtual ~Taxed() = default;
};

class Payment final : public Taxed {
public:
  explicit Payment(int cents) : cents_(cents) {}

  int total() const override { return cents_ + cents_ / 5; }

private:
  const int cents_;
};
