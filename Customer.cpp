#include "Customer.h"
#include <algorithm>

Customer::Customer(
    const std::string& customerName,
    const BurgerRecipe& burger,
    bool fries,
    bool cola,
    int maxWait
)
    : name(customerName),
    wantedBurger(burger),
    wantsFries(fries),
    wantsCola(cola),
    patience(maxWait),
    maxPatience(maxWait) {}

void Customer::decreasePatience(int amount) {
    patience = std::max(0, patience - amount);
}

bool Customer::leftAngry() const {
    return patience <= 0;
}

int Customer::totalOrderValue() const {
    int sum = wantedBurger.getPrice();
    if (wantsFries) sum += 1500;
    if (wantsCola) sum += 1500;
    return sum;
}

std::string Customer::orderSummary() const {
    std::string text = wantedBurger.getName();
    if (wantsFries) text += " + °¨ÀÚÆ¢±è";
    if (wantsCola) text += " + ÄÝ¶ó";
    return text + " ÁÖ¼¼¿ä!";
}

const std::string& Customer::getName() const {
    return name;
}

const BurgerRecipe& Customer::getWantedBurger() const {
    return wantedBurger;
}

bool Customer::getWantsFries() const {
    return wantsFries;
}

bool Customer::getWantsCola() const {
    return wantsCola;
}

int Customer::getPatience() const {
    return patience;
}

int Customer::getMaxPatience() const {
    return maxPatience;
}