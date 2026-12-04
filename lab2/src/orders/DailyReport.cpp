#include "orders/DailyReport.h"

namespace repair {
DailyReport::DailyReport(int day, int received, int delivered, Money revenue, Money expenses, int notifications)
    : day_(day), received_(received), delivered_(delivered), revenue_(revenue), expenses_(expenses),
      notifications_(notifications) {
    requireRange(day_, 1, maxDay, "день отчёта");
    requireRange(received_, 0, maxQuantity, "принято");
    requireRange(delivered_, 0, maxQuantity, "выдано");
    requireMoney(revenue_);
    requireMoney(expenses_);
    requireRange(notifications_, 0, maxQuantity, "уведомления");
}

Money DailyReport::netCashFlow() const {
    return revenue_ - expenses_;
}

std::string DailyReport::summary() const {
    std::ostringstream out;
    out << "День " << day_ << "; принято " << received_ << "; выдано " << delivered_
        << "; выручка " << revenue_ << "; расходы " << expenses_
        << "; денежный поток " << netCashFlow() << "; уведомлений " << notifications_;
    return out.str();
}

}
