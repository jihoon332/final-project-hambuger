#include "MenuItem.h"
#include <algorithm>
#include <cstdlib>

BurgerRecipe::BurgerRecipe() : name("기본 버거"), price(5000) {}

BurgerRecipe::BurgerRecipe(
    const std::string& burgerName,
    const std::vector<Layer>& toppings,
    int basePrice
)
    : name(burgerName), requiredToppings(toppings), price(basePrice) {}

bool BurgerRecipe::addLayer(Layer layer, std::string& outMessage) {
    bool hasBottom = std::find(layers.begin(), layers.end(), Layer::BUN_BOTTOM) != layers.end();
    bool hasCookedPatty = std::find(layers.begin(), layers.end(), Layer::PATTY_COOKED) != layers.end();
    bool hasTop = std::find(layers.begin(), layers.end(), Layer::BUN_TOP) != layers.end();

    if (hasTop) {
        outMessage = "이미 상단번을 덮었습니다! 더 이상 재료를 쌓을 수 없습니다.";
        return false;
    }

    if (layer == Layer::BUN_BOTTOM) {
        if (!layers.empty()) {
            outMessage = "하단번은 맨 처음에 올려야 합니다.";
            return false;
        }
        layers.push_back(layer);
        outMessage = "하단번을 올렸습니다. 다음은 생패티를 올려보세요.";
        return true;
    }

    if (layer == Layer::PATTY_RAW) {
        if (!hasBottom) {
            outMessage = "하단번을 먼저 올려야 패티를 올릴 수 있습니다.";
            return false;
        }
        layers.push_back(layer);
        outMessage = "생패티를 올렸습니다. 턴이 지나면 익습니다!";
        return true;
    }

    if (layer == Layer::PATTY_COOKED) {
        if (!hasBottom) {
            outMessage = "하단번을 먼저 올려야 익힌 패티를 올릴 수 있습니다.";
            return false;
        }
        layers.push_back(layer);
        outMessage = "익힌 패티를 버거에 올렸습니다.";
        return true;
    }

    if (layer == Layer::CHEESE || layer == Layer::LETTUCE || layer == Layer::TOMATO) {
        if (!hasCookedPatty) {
            outMessage = "익힌 패티가 올라간 뒤에 토핑을 넣을 수 있습니다.";
            return false;
        }
        layers.push_back(layer);
        outMessage = layerToString(layer) + " 토핑을 올렸습니다.";
        return true;
    }

    if (layer == Layer::BUN_TOP) {
        if (!hasCookedPatty) {
            outMessage = "익힌 패티가 있어야 상단번을 덮을 수 있습니다.";
            return false;
        }
        layers.push_back(layer);
        outMessage = "상단번을 덮어 버거 조립을 마쳤습니다.";
        return true;
    }

    outMessage = "올릴 수 없는 재료입니다.";
    return false;
}

void BurgerRecipe::popLayer() {
    if (!layers.empty()) {
        layers.pop_back();
    }
}

void BurgerRecipe::clearLayers() {
    layers.clear();
}

void BurgerRecipe::advancePattyCooking() {
    for (Layer& l : layers) {
        if (l == Layer::PATTY_RAW) {
            l = Layer::PATTY_COOKED;
        }
        else if (l == Layer::PATTY_COOKED) {
            l = Layer::PATTY_BURNT;
        }
    }
}

bool BurgerRecipe::isCompleteAndValid() const {
    if (layers.size() < 3) return false;
    if (layers.front() != Layer::BUN_BOTTOM || layers.back() != Layer::BUN_TOP) return false;

    bool cookedPattyFound = false;
    for (Layer l : layers) {
        if (l == Layer::PATTY_RAW || l == Layer::PATTY_BURNT) {
            return false;
        }
        if (l == Layer::PATTY_COOKED) {
            cookedPattyFound = true;
        }
    }
    return cookedPattyFound;
}

bool BurgerRecipe::matches(const BurgerRecipe& target) const {
    if (!isCompleteAndValid()) return false;

    std::vector<Layer> currentToppings;
    for (Layer l : layers) {
        if (l == Layer::CHEESE || l == Layer::LETTUCE || l == Layer::TOMATO) {
            currentToppings.push_back(l);
        }
    }

    std::vector<Layer> sortedCurrent = currentToppings;
    std::vector<Layer> sortedTarget = target.requiredToppings;
    std::sort(sortedCurrent.begin(), sortedCurrent.end());
    std::sort(sortedTarget.begin(), sortedTarget.end());

    return sortedCurrent == sortedTarget;
}

const std::string& BurgerRecipe::getName() const {
    return name;
}

const std::vector<Layer>& BurgerRecipe::getLayers() const {
    return layers;
}

const std::vector<Layer>& BurgerRecipe::getRequiredToppings() const {
    return requiredToppings;
}

int BurgerRecipe::getPrice() const {
    return price;
}

std::string BurgerRecipe::layerToString(Layer layer) {
    switch (layer) {
    case Layer::BUN_BOTTOM:   return "하단번";
    case Layer::PATTY_RAW:    return "패티(생)";
    case Layer::PATTY_COOKED: return "패티(익힘)";
    case Layer::PATTY_BURNT:  return "패티(탐!)";
    case Layer::CHEESE:       return "치즈";
    case Layer::LETTUCE:      return "양상추";
    case Layer::TOMATO:       return "토마토";
    case Layer::BUN_TOP:      return "상단번";
    default:                  return "미상";
    }
}

BurgerRecipe BurgerRecipe::randomBurger(int seed) {
    int mode = (std::rand() + seed) % 3;
    if (mode == 0) {
        return BurgerRecipe("치즈버거", { Layer::CHEESE }, 5000);
    }
    if (mode == 1) {
        return BurgerRecipe("프레시버거", { Layer::LETTUCE, Layer::TOMATO }, 6000);
    }
    return BurgerRecipe("슈퍼버거", { Layer::CHEESE, Layer::LETTUCE, Layer::TOMATO }, 7000);
}