#include "intake/ReceptionDesk.h"
#include "exceptions/ScheduleConflictException.h"
#include "exceptions/CapacityExceededException.h"

namespace repair {
ReceptionDesk::ReceptionDesk(int dailyCapacity)
    : nextReceipt_(1), dailyCapacity_(dailyCapacity), acceptedToday_(0), day_(1) {
    requireRange(dailyCapacity_, 1, maxQuantity, "вместимость приёмки");
}

void ReceptionDesk::schedule(Appointment appointment) {
    if (appointment.day() < day_) { throw ScheduleConflictException("Запись в прошлом"); }
    appointment.confirm();
    if (std::any_of(appointments_.begin(), appointments_.end(),
        [&](const auto& current) { return current.overlaps(appointment); })) {
        throw ScheduleConflictException("Время уже занято");
    }
    appointments_.push_back(std::move(appointment));
}

IntakeReceipt ReceptionDesk::accept(IntakeRequest request, IntakeChecklist checklist) {
    if (acceptedToday_ >= dailyCapacity_) { throw CapacityExceededException("Лимит приёма исчерпан"); }
    request.accept();
    checklist.verify(request.device());
    const int nextNumber = addQuantity(nextReceipt_, 1);
    IntakeReceipt receipt(nextReceipt_, std::move(request), std::move(checklist), day_);
    nextReceipt_ = nextNumber;
    ++acceptedToday_;
    return receipt;
}

void ReceptionDesk::advanceDay() {
    requireRange(day_, 1, maxDay - 1, "день");
    ++day_;
    acceptedToday_ = 0;
}

int ReceptionDesk::scheduledToday() const {
    return static_cast<int>(std::count_if(appointments_.begin(), appointments_.end(), [this](const Appointment& item) {
        return item.day() == day_ && item.isConfirmed();
    }));
}

int ReceptionDesk::day() const noexcept {
    return day_;
}

}
