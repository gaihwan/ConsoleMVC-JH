#include <iostream>
#include "CounterModel.h"
#include "CounterController.h"
#include "ConsoleView.h"
#include "IView.h"

// ================================================================
//  DEBUG : gmock/gtest 테스트
// ================================================================
#ifdef _DEBUG

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::InSequence;

class MockView : public IView {
public:
    MOCK_METHOD(void, render, (int value), (override));
};

// --- CounterModel ---
TEST(CounterModelTest, InitialValueIsZero) {
    CounterModel model;
    EXPECT_EQ(0, model.getValue());
}

TEST(CounterModelTest, IncrementIncreasesValue) {
    CounterModel model;
    model.increment();
    EXPECT_EQ(1, model.getValue());
}

TEST(CounterModelTest, DecrementDecreasesValue) {
    CounterModel model;
    model.increment();
    model.increment();
    model.decrement();
    EXPECT_EQ(1, model.getValue());
}

TEST(CounterModelTest, ResetSetsValueToZero) {
    CounterModel model;
    model.increment();
    model.increment();
    model.reset();
    EXPECT_EQ(0, model.getValue());
}

// --- CounterController (MockView) ---
TEST(CounterControllerTest, IncrementRendersOne) {
    CounterModel model;
    MockView view;
    CounterController controller(&model, &view);

    EXPECT_CALL(view, render(1)).Times(1);
    controller.handleIncrement();
}

TEST(CounterControllerTest, DecrementRendersCorrectValue) {
    CounterModel model;
    MockView view;
    CounterController controller(&model, &view);

    model.increment();
    EXPECT_CALL(view, render(0)).Times(1);
    controller.handleDecrement();
}

TEST(CounterControllerTest, ResetRendersZero) {
    CounterModel model;
    MockView view;
    CounterController controller(&model, &view);

    model.increment();
    model.increment();
    EXPECT_CALL(view, render(0)).Times(1);
    controller.handleReset();
}

TEST(CounterControllerTest, SequentialActionsCallRenderInOrder) {
    CounterModel model;
    MockView view;
    CounterController controller(&model, &view);

    InSequence seq;
    EXPECT_CALL(view, render(1));
    EXPECT_CALL(view, render(2));
    EXPECT_CALL(view, render(1));
    EXPECT_CALL(view, render(0));

    controller.handleIncrement();
    controller.handleIncrement();
    controller.handleDecrement();
    controller.handleReset();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}

// ================================================================
//  RELEASE : 인터랙티브 콘솔 UI
// ================================================================
#else

static void printHeader() {
    std::cout << "\n";
    std::cout << "=========================================\n";
    std::cout << "         MVC Counter Application\n";
    std::cout << "=========================================\n";
}

static void printMenu() {
    std::cout << "\n";
    std::cout << "  [+]  Increment\n";
    std::cout << "  [-]  Decrement\n";
    std::cout << "  [r]  Reset\n";
    std::cout << "  [q]  Quit\n";
    std::cout << "\n";
    std::cout << "Command > ";
}

int main() {
    CounterModel      model;
    ConsoleView       view;
    CounterController controller(&model, &view);

    printHeader();
    std::cout << "Initial  ";
    view.render(model.getValue());

    char cmd = 0;
    while (true) {
        printMenu();
        std::cin >> cmd;

        switch (cmd) {
        case '+':
            std::cout << ">> Increment  ";
            controller.handleIncrement();
            break;
        case '-':
            std::cout << ">> Decrement  ";
            controller.handleDecrement();
            break;
        case 'r': case 'R':
            std::cout << ">> Reset      ";
            controller.handleReset();
            break;
        case 'q': case 'Q':
            std::cout << "\nBye!\n";
            return 0;
        default:
            std::cout << "  Unknown command. Use +, -, r, q\n";
            break;
        }
    }
}

#endif
