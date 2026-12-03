#include "ShopEngine.h"
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>

ShopEngine::ShopEngine()
    : day(1),
    turnsLeft(30),
    sales(0),
    goalSales(18000),
    combo(0),
    customerNumber(1),
    grillState(GrillState::EMPTY),
    hasFries(false),
    hasCola(false),
    logMessage("영업 시작! 두 손이라 한 번에 최대 2가지만 입력할 수 있습니다.") {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    enqueueCustomer();
}

void ShopEngine::enqueueCustomer() {
    BurgerRecipe recipe = BurgerRecipe::randomBurger(customerNumber + day);
    bool fries = (std::rand() % 2) == 1;
    bool cola = (std::rand() % 2) == 1;
    int wait = (day == 1) ? 14 : 11;

    std::string label = "손님" + std::to_string(customerNumber++);
    queue.emplace_back(label, recipe, fries, cola, wait);
}

void ShopEngine::resetTray() {
    prepBurger.clearLayers();
    hasFries = false;
    hasCola = false;
}

void ShopEngine::advanceGrill() {
    if (grillState == GrillState::RAW) {
        grillState = GrillState::COOKED;
    }
    else if (grillState == GrillState::COOKED) {
        grillState = GrillState::BURNT;
    }
}

std::string ShopEngine::grillStateLabel() const {
    switch (grillState) {
    case GrillState::EMPTY:  return "비어 있음";
    case GrillState::RAW:    return "패티(생고기 - 다음 턴에 익음)";
    case GrillState::COOKED: return "패티(익힘 - 13번으로 꺼내기 가능!)";
    case GrillState::BURNT:  return "패티(탐! - 13번으로 폐기 필요)";
    default:                 return "알수없음";
    }
}

void ShopEngine::stepTurn(int patienceCost, bool cookProgress) {
    if (cookProgress) {
        advanceGrill();
    }
    if (turnsLeft > 0) {
        --turnsLeft;
    }
    if (!queue.empty()) {
        queue.front().decreasePatience(patienceCost);
        if (queue.front().leftAngry()) {
            combo = 0;
            logMessage = queue.front().getName() + "이(가) 기다리다 돌아갔습니다!";
            queue.pop_front();
            resetTray();
            enqueueCustomer();
        }
    }
}

void ShopEngine::tryServe() {
    if (queue.empty()) {
        enqueueCustomer();
        return;
    }

    const Customer& c = queue.front();
    bool burgerOk = prepBurger.matches(c.getWantedBurger());
    bool friesOk = (hasFries == c.getWantsFries());
    bool colaOk = (hasCola == c.getWantsCola());

    if (burgerOk && friesOk && colaOk) {
        ++combo;
        int tip = (combo > 1) ? (combo - 1) * 500 : 0;
        int earned = c.totalOrderValue() + tip;
        sales += earned;
        logMessage = c.getName() + " 서빙 성공! +" + std::to_string(earned) + "원 (콤보 x" + std::to_string(combo) + ")";
        queue.pop_front();
        resetTray();
        enqueueCustomer();
    }
    else {
        combo = 0;
        logMessage = "주문과 다릅니다! (버거 굽기/토핑과 감자튀김·콜라 여부를 확인하세요)";
    }
}

void ShopEngine::printGuide() const {
    std::cout << "\n[햄버거 만드는 법 안내]\n";
    std::cout << " 1. 2번으로 불판에 생패티를 올립니다. (1턴 지나면 익힘, 한 턴 더 지나면 탐!)\n";
    std::cout << " 2. 1번으로 하단번을 올린 뒤, 13번으로 불판의 익힌 패티를 꺼내 올립니다.\n";
    std::cout << " 3. 손님 필요 토핑으로 토핑을 넣고 6번 상단번을 덮습니다.\n";
    std::cout << " 4. 두 손이라 한 번 입력에 최대 2개까지만 입력됩니다. (예: 2, 1)\n";
}

void ShopEngine::printHud() const {
    std::cout << "\n==========================================================\n";
    std::cout << " [Day " << day << "] 남은 턴: " << turnsLeft
        << " | 매출: " << sales << "/" << goalSales << "원 | 콤보: " << combo << "\n";
    std::cout << "----------------------------------------------------------\n";

    if (!queue.empty()) {
        const Customer& c = queue.front();
        std::cout << " " << c.getName() << " (인내심 " << c.getPatience() << "/" << c.getMaxPatience() << ")\n";
        std::cout << " 주문 대사: \"" << c.orderSummary() << "\"\n";
        std::cout << " 필요 토핑: ";
        const auto& req = c.getWantedBurger().getRequiredToppings();
        if (req.empty()) {
            std::cout << "없음";
        }
        else {
            for (size_t i = 0; i < req.size(); ++i) {
                std::cout << BurgerRecipe::layerToString(req[i]);
                if (i + 1 < req.size()) std::cout << ", ";
            }
        }
        std::cout << "\n";
    }

    std::cout << "----------------------------------------------------------\n";
    std::cout << " 불판(그릴) 상태: " << grillStateLabel() << "\n";
    std::cout << " 현재 버거: ";
    const auto& cur = prepBurger.getLayers();
    if (cur.empty()) {
        std::cout << "(비어 있음)";
    }
    else {
        for (size_t i = 0; i < cur.size(); ++i) {
            std::cout << BurgerRecipe::layerToString(cur[i]);
            if (i + 1 < cur.size()) std::cout << " -> ";
        }
    }
    std::cout << "\n 준비된 추가 메뉴: ";
    std::cout << "감자튀김(" << (hasFries ? "O" : "X") << ") / ";
    std::cout << "콜라(" << (hasCola ? "O" : "X") << ")\n";
    std::cout << " 알림: " << logMessage << "\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << " 1:하단번  2:불판에 생패티올리기  3:치즈  4:양상추  5:토마토  6:상단번\n";
    std::cout << " 7:감자튀김   8:콜라   9:마지막재료취소  10:트레이비우기\n";
    std::cout << " 11:서빙하기  12:1턴기다리기  13:불판에서 패티꺼내기  0:영업종료\n";
    std::cout << " 선택 (최대 2개, 예: 2, 1): ";
}

bool ShopEngine::advanceDayOrEnd() {
    std::cout << "\n================== Day " << day << " 정산 ==================\n";
    std::cout << " 일일 매출: " << sales << "원 / 목표: " << goalSales << "원\n";
    if (sales >= goalSales) {
        std::cout << " 목표 달성! 다음 날로 넘어갑니다.\n";
        ++day;
        turnsLeft = 28;
        goalSales += 12000;
        grillState = GrillState::EMPTY;
        queue.clear();
        resetTray();
        enqueueCustomer();
        return true;
    }
    std::cout << " 목표 매출 미달로 영업이 종료됩니다.\n";
    return false;
}

bool ShopEngine::executeCommand(int cmd, bool& shouldQuit) {
    if (cmd == 0) {
        std::cout << "영업을 종료합니다. 최종 매출: " << sales << "원\n";
        shouldQuit = true;
        return false;
    }

    std::string msg;
    switch (cmd) {
    case 1:
        prepBurger.addLayer(Layer::BUN_BOTTOM, msg);
        logMessage = msg;
        stepTurn(1, true);
        return true;
    case 2:
        if (grillState != GrillState::EMPTY) {
            logMessage = "불판에 이미 패티가 있습니다! 먼저 13번으로 꺼내세요.";
        }
        else {
            grillState = GrillState::RAW;
            logMessage = "불판에 생패티를 올렸습니다. 1턴 지나면 익습니다!";
            stepTurn(1, false);
        }
        return true;
    case 3:
        prepBurger.addLayer(Layer::CHEESE, msg);
        logMessage = msg;
        stepTurn(1, true);
        return true;
    case 4:
        prepBurger.addLayer(Layer::LETTUCE, msg);
        logMessage = msg;
        stepTurn(1, true);
        return true;
    case 5:
        prepBurger.addLayer(Layer::TOMATO, msg);
        logMessage = msg;
        stepTurn(1, true);
        return true;
    case 6:
        prepBurger.addLayer(Layer::BUN_TOP, msg);
        logMessage = msg;
        stepTurn(1, true);
        return true;
    case 7:
        hasFries = !hasFries;
        logMessage = hasFries ? "감자튀김을 준비했습니다." : "감자튀김을 치웠습니다.";
        return true;
    case 8:
        hasCola = !hasCola;
        logMessage = hasCola ? "콜라를 준비했습니다." : "콜라를 치웠습니다.";
        return true;
    case 9:
        prepBurger.popLayer();
        logMessage = "마지막 재료를 뺐습니다.";
        return true;
    case 10:
        resetTray();
        logMessage = "트레이를 모두 비웠습니다.";
        return true;
    case 11:
        tryServe();
        stepTurn(1, true);
        return true;
    case 12:
        logMessage = "1턴 진행했습니다.";
        stepTurn(1, true);
        return true;
    case 13:
        if (grillState == GrillState::EMPTY) {
            logMessage = "불판이 비어 있습니다. 먼저 2번으로 생패티를 올리세요.";
        }
        else if (grillState == GrillState::RAW) {
            logMessage = "아직 생고기입니다! 1턴 기다린 뒤에 꺼내세요.";
        }
        else if (grillState == GrillState::BURNT) {
            grillState = GrillState::EMPTY;
            logMessage = "탄 패티를 버렸습니다. 불판이 비워졌습니다.";
        }
        else if (grillState == GrillState::COOKED) {
            if (prepBurger.addLayer(Layer::PATTY_COOKED, msg)) {
                grillState = GrillState::EMPTY;
            }
            logMessage = msg;
        }
        return true;
    default:
        logMessage = "올바른 번호를 입력해 주세요.";
        return false;
    }
}

std::vector<int> ShopEngine::parseCommands(const std::string& line, bool& parseOk) const {
    std::vector<int> result;
    std::stringstream ss(line);
    std::string token;
    parseOk = true;

    while (std::getline(ss, token, ',')) {
        size_t start = 0;
        while (start < token.size() && std::isspace(static_cast<unsigned char>(token[start]))) {
            ++start;
        }
        size_t end = token.size();
        while (end > start && std::isspace(static_cast<unsigned char>(token[end - 1]))) {
            --end;
        }
        std::string trimmed = token.substr(start, end - start);
        if (trimmed.empty()) {
            parseOk = false;
            return {};
        }
        for (char ch : trimmed) {
            if (!std::isdigit(static_cast<unsigned char>(ch))) {
                parseOk = false;
                return {};
            }
        }
        result.push_back(std::stoi(trimmed));
        if (static_cast<int>(result.size()) > MAX_HANDS_PER_INPUT) {
            parseOk = false;
            return {};
        }
    }

    if (result.empty()) {
        parseOk = false;
    }
    return result;
}

void ShopEngine::start() {
    printGuide();

    std::string line;
    while (turnsLeft > 0) {
        printHud();
        if (!std::getline(std::cin, line)) {
            break;
        }

        bool parseOk = false;
        std::vector<int> cmds = parseCommands(line, parseOk);
        if (!parseOk) {
            logMessage = "두 손이라 한 번에 1개 또는 2개까지만 입력할 수 있습니다! (예: 2, 1)";
            continue;
        }

        bool shouldQuit = false;
        for (int cmd : cmds) {
            if (turnsLeft <= 0) break;
            int prevDay = day;
            bool valid = executeCommand(cmd, shouldQuit);
            if (shouldQuit) {
                return;
            }
            if (!valid) {
                break;
            }
            if (sales >= goalSales) {
                if (!advanceDayOrEnd()) {
                    return;
                }
                if (day != prevDay) {
                    break;
                }
            }
        }
    }

    if (turnsLeft == 0 && sales < goalSales) {
        advanceDayOrEnd();
    }
}