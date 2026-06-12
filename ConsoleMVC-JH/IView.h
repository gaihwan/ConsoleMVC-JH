#pragma once

class IView {
public:
    virtual ~IView() = default;
    virtual void render(int value) = 0;
};
