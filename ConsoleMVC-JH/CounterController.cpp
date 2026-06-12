#include "CounterController.h"

void CounterController::handleIncrement() {
    model_->increment();
    view_->render(model_->getValue());
}

void CounterController::handleDecrement() {
    model_->decrement();
    view_->render(model_->getValue());
}

void CounterController::handleReset() {
    model_->reset();
    view_->render(model_->getValue());
}
