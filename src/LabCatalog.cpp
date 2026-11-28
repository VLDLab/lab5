#include "LabCatalog.h"

#include <numeric>
#include <ostream>
#include <istream>

Money LabCatalog::totalResidualValue() const {
    return std::accumulate(
        pcs_.begin(),
        pcs_.end(),
        Money{},
        [](Money acc, const LabPc& pc) { return acc + pc.residualValue(); }
    );
}

void LabCatalog::save(std::ostream& os) const {
    os << pcs_.size() << '\n';
    for (const auto& pc : pcs_) {
        os << pc << '\n';
    }
}

void LabCatalog::load(std::istream& is) {
    std::size_t count = 0;
    if (!(is >> count)) {
        is.setstate(std::ios::failbit);
        return;
    }

    std::vector<LabPc> loaded;
    loaded.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        LabPc pc;
        if (!(is >> pc)) {
            is.setstate(std::ios::failbit);
            return;
        }
        loaded.push_back(std::move(pc));
    }

    pcs_ = std::move(loaded);
}