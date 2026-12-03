#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "MenuItem.h"
#include <string>

class Customer {
private:
    std::string name;
    BurgerRecipe wantedBurger;
    bool wantsFries;
    bool wantsCola;
    int patience;
    int maxPatience;

public:
    Customer(
        const std::string& customerName,
        const BurgerRecipe& burger,
        bool fries,
        bool cola,
        int maxWait
    );

    void decreasePatience(int amount = 1);
    bool leftAngry() const;
    int totalOrderValue() const;
    std::string orderSummary() const;

    const std::string& getName() const;
    const BurgerRecipe& getWantedBurger() const;
    bool getWantsFries() const;
    bool getWantsCola() const;
    int getPatience() const;
    int getMaxPatience() const;
};

#endif#pragma once
