#ifndef SHOPENGINE_H
#define SHOPENGINE_H

#include "Customer.h"
#include "MenuItem.h"
#include <deque>
#include <string>
#include <vector>

enum class GrillState {
    EMPTY,
    RAW,
    COOKED,
    BURNT
};

class ShopEngine {
private:
    static const int MAX_HANDS_PER_INPUT = 2;

    int day;
    int turnsLeft;
    int sales;
    int goalSales;
    int combo;
    int customerNumber;

    GrillState grillState;
    BurgerRecipe prepBurger;
    bool hasFries;
    bool hasCola;
    std::deque<Customer> queue;
    std::string logMessage;

    void enqueueCustomer();
    void resetTray();
    void advanceGrill();
    std::string grillStateLabel() const;
    void stepTurn(int patienceCost, bool cookProgress);
    void tryServe();
    void printGuide() const;
    void printHud() const;
    bool advanceDayOrEnd();
    bool executeCommand(int cmd, bool& shouldQuit);
    std::vector<int> parseCommands(const std::string& line, bool& parseOk) const;

public:
    ShopEngine();
    void start();
};

#endif