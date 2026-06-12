#pragma once

class CounterModel {
public:
    CounterModel() : value_(0) {}

    void increment() { ++value_; }
    void decrement() { --value_; }
    void reset()     { value_ = 0; }

    int getValue() const { return value_; }

private:
    int value_;
};
