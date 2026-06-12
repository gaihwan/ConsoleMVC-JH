#pragma once
#include "CounterModel.h"
#include "IView.h"

class CounterController {
public:
    CounterController(CounterModel* model, IView* view)
        : model_(model), view_(view) {}

    void handleIncrement();
    void handleDecrement();
    void handleReset();

private:
    CounterModel* model_;
    IView*        view_;
};
