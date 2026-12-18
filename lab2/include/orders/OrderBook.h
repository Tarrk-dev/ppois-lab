#pragma once
#include "DomainRules.h"
#include "orders/RepairOrder.h"

namespace repair {

// Реестр фактических заказов ремонтной фирмы.
class OrderBook {
public:
    OrderBook(std::string name, int capacity);
    // Предотвращает дублирование открытого ремонта устройства.
    bool containsOpenDevice(const Device& device) const;
    // Регистрирует квитанцию как уникальный заказ.
    std::shared_ptr<RepairOrder> registerOrder(const IntakeReceipt& receipt);
    std::shared_ptr<RepairOrder> find(int number) const; // Находит реальный объект заказа по номеру для оператора.
    int receivedOn(int day) const; // Считает принятые заказы за день.
    int deliveredOn(int day) const; // Считает выданные ремонты за день.
    int openCount() const; // Определяет незакрытые заказы.
    const std::vector<std::shared_ptr<RepairOrder>>& orders() const noexcept; // Заказы.

private:
    std::vector<std::shared_ptr<RepairOrder>> orders_; // Зарегистрированные заказы.
    int capacity_; // Максимальное количество заказов.
    std::string name_; // Название реестра.
};
}
