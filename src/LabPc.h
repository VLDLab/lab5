#pragma once

#include "Money.h"
#include <iosfwd>
#include <string>
#include <tuple>

class LabPc {
public:
    LabPc() = default;
    LabPc(std::string inv_number,
        std::string model,
        std::string cpu,
        int ram_gb,
        Money residual_value)
        : inv_number_(std::move(inv_number))
        , model_(std::move(model))
        , cpu_(std::move(cpu))
        , ram_gb_(ram_gb)
        , residual_value_(residual_value) {
    }

    [[nodiscard]] const std::string& invNumber() const noexcept { return inv_number_; }
    [[nodiscard]] const std::string& model() const noexcept { return model_; }
    [[nodiscard]] const std::string& cpu() const noexcept { return cpu_; }
    [[nodiscard]] int ramGb() const noexcept { return ram_gb_; }
    [[nodiscard]] Money residualValue() const noexcept { return residual_value_; }

private:
    std::string inv_number_;
    std::string model_;
    std::string cpu_;
    int ram_gb_ = 0;
    Money residual_value_;
};

inline bool operator==(const LabPc& lhs, const LabPc& rhs) {
    return lhs.invNumber() == rhs.invNumber();
}

inline bool operator!=(const LabPc& lhs, const LabPc& rhs) {
    return !(lhs == rhs);
}

inline bool operator<(const LabPc& lhs, const LabPc& rhs) {
    return std::forward_as_tuple(lhs.model(), lhs.cpu(), lhs.ramGb())
        < std::forward_as_tuple(rhs.model(), rhs.cpu(), rhs.ramGb());
}

inline bool operator>(const LabPc& lhs, const LabPc& rhs) {
    return rhs < lhs;
}

inline bool operator<=(const LabPc& lhs, const LabPc& rhs) {
    return !(rhs < lhs);
}

inline bool operator>=(const LabPc& lhs, const LabPc& rhs) {
    return !(lhs < rhs);
}

std::ostream& operator<<(std::ostream& os, const LabPc& pc);
std::istream& operator>>(std::istream& is, LabPc& pc);