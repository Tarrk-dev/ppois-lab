#include "quality/WarrantyService.h"
#include "exceptions/QualityCheckException.h"
#include "exceptions/WarrantyException.h"

namespace repair {
WarrantyService::WarrantyService()
    : resolvedCount_(0) {
}

std::shared_ptr<Warranty> WarrantyService::issue(const InspectionReport& report, const DiagnosticReport& diagnosis,
    const ServicePolicy& policy, int day) {
    const auto& device = diagnosis.device();
    if (!diagnosis.isFinalized() || !report.permitsRelease(device) || day < report.day()) {
        throw QualityCheckException("Гарантия требует успешного контроля");
    }
    auto warranty = std::make_shared<Warranty>(device, diagnosis.faults(), day, policy.warrantyDays(device));
    warranties_.push_back(warranty);
    return warranty;
}

int WarrantyService::submit(const std::shared_ptr<Warranty>& warranty, const Fault& fault, int day) {
    if (std::find(warranties_.begin(), warranties_.end(), warranty) == warranties_.end()) { throw WarrantyException("Гарантия не найдена"); }
    WarrantyClaim claim(warranty, fault, day);
    claim.submit();
    const int index = addQuantity(static_cast<int>(claims_.size()), 1);
    claims_.push_back(claim);
    return index;
}

void WarrantyService::resolve(int number) {
    requireRange(number, 1, static_cast<int>(claims_.size()), "номер обращения");
    claims_.at(static_cast<std::size_t>(number - 1)).resolve();
    ++resolvedCount_;
}

int WarrantyService::openCount() const {
    return static_cast<int>(claims_.size()) - resolvedCount_;
}

}
