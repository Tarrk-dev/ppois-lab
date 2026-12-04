#pragma once

#include <algorithm>
#include <cstdint>
#include <memory>
#include <numeric>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "exceptions/InvalidDataException.h"
#include "exceptions/InvalidStateException.h"

namespace repair {
using Money = std::int64_t; // Стоимость в целых денежных единицах.
constexpr int maxQuantity = 1000000;
constexpr int maxDay = 365000;
constexpr int minutesPerHour = 60;
constexpr int percentBase = 100;
constexpr Money maxMoney = 1000000000000LL;

void requireText(const std::string& value, const std::string& field);
void requireRange(int value, int minimum, int maximum, const std::string& field);
void requireMoney(Money value);
Money addMoney(Money first, Money second);
Money multiplyMoney(Money amount, int quantity);
Money percentOf(Money amount, int percent);
int addQuantity(int first, int second);
}
