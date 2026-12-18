#include "orders/OrderBook.h"
#include "exceptions/CapacityExceededException.h"

namespace repair {
OrderBook::OrderBook(std::string name, int capacity)
    : capacity_(capacity), name_(std::move(name)) {
    requireText(name_, "реестр заказов");
    requireRange(capacity_, 1, maxQuantity, "вместимость");
}

bool OrderBook::containsOpenDevice(const Device& device) const {
    return std::any_of(orders_.begin(), orders_.end(), [&](const auto& order) { return order->isOpen() && order->device().sameDevice(device); });
}

std::shared_ptr<RepairOrder> OrderBook::registerOrder(const IntakeReceipt& receipt) {
    if (static_cast<int>(orders_.size()) >= capacity_) { throw CapacityExceededException("Реестр заполнен"); }
    if (containsOpenDevice(receipt.request().device()) || std::any_of(orders_.begin(), orders_.end(),
        [&](const auto& order) { return order->number() == receipt.number(); })) {
        throw InvalidDataException("Заказ уже существует");
    }
    auto order = std::make_shared<RepairOrder>(receipt);
    orders_.push_back(order);
    return order;
}

std::shared_ptr<RepairOrder> OrderBook::find(int number) const {
    const auto found = std::find_if(orders_.begin(), orders_.end(),
        [&](const auto& order) { return order->number() == number; });
    if (found == orders_.end()) { throw InvalidDataException("Заказ не найден"); }
    return *found;
}

int OrderBook::receivedOn(int day) const {
    return static_cast<int>(std::count_if(orders_.begin(), orders_.end(), [&](const auto& order) { return order->receipt().day() == day; }));
}

int OrderBook::deliveredOn(int day) const {
    return static_cast<int>(std::count_if(orders_.begin(), orders_.end(), [&](const auto& order) {
        return order->state() == RepairOrder::State::Delivered && order->delivery().day() == day;
    }));
}

int OrderBook::openCount() const {
    return static_cast<int>(std::count_if(orders_.begin(), orders_.end(), [](const auto& order) { return order->isOpen(); }));
}

const std::vector<std::shared_ptr<RepairOrder>>& OrderBook::orders() const noexcept {
    return orders_;
}

}
