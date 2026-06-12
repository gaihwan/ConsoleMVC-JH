#pragma once
#include "IView.h"

class ConsoleView : public IView {
public:
    void render(int value) override;
};
