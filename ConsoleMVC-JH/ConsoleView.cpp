#include "ConsoleView.h"
#include <iostream>

void ConsoleView::render(int value) {
    std::cout << "[View] Counter = " << value << "\n";
}
