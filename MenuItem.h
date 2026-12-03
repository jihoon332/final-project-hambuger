#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
#include <vector>

enum class Layer {
    BUN_BOTTOM,
    PATTY_RAW,
    PATTY_COOKED,
    PATTY_BURNT,
    CHEESE,
    LETTUCE,
    TOMATO,
    BUN_TOP
};

class BurgerRecipe {
private:
    std::string name;
    std::vector<Layer> layers;
    std::vector<Layer> requiredToppings;
    int price;

public:
    BurgerRecipe();
    BurgerRecipe(
        const std::string& burgerName,
        const std::vector<Layer>& toppings,
        int basePrice
    );

    bool addLayer(Layer layer, std::string& outMessage);
    void popLayer();
    void clearLayers();
    void advancePattyCooking();

    bool isCompleteAndValid() const;
    bool matches(const BurgerRecipe& target) const;

    const std::string& getName() const;
    const std::vector<Layer>& getLayers() const;
    const std::vector<Layer>& getRequiredToppings() const;
    int getPrice() const;

    static std::string layerToString(Layer layer);
    static BurgerRecipe randomBurger(int seed);
};

#endif#pragma once
