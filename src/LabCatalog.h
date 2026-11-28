#pragma once

#include "LabPc.h"
#include "Money.h"
#include <iosfwd>
#include <vector>

class LabCatalog {
public:
    void addPc(const LabPc& pc) { pcs_.push_back(pc); }
    [[nodiscard]] const std::vector<LabPc>& items() const noexcept { return pcs_; }
    [[nodiscard]] std::vector<LabPc>& items() noexcept { return pcs_; }

    Money totalResidualValue() const;

    void save(std::ostream& os) const;
    void load(std::istream& is);

private:
    std::vector<LabPc> pcs_;
};
