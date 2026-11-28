#include "LabPc.h"

#include <iomanip>
#include <istream>
#include <ostream>

std::ostream& operator<<(std::ostream& os, const LabPc& pc) {
    const auto saved_flags = os.flags();
    const char saved_fill = os.fill();

    os << std::quoted(pc.invNumber()) << ' '
        << std::quoted(pc.model()) << ' '
        << std::quoted(pc.cpu()) << ' '
        << pc.ramGb() << ' '
        << pc.residualValue();

    os.flags(saved_flags);
    os.fill(saved_fill);
    return os;
}

std::istream& operator>>(std::istream& is, LabPc& pc) {
    std::string inv;
    std::string model;
    std::string cpu;
    int ram = 0;
    Money value;

    if (!(is >> std::quoted(inv)
        >> std::quoted(model)
        >> std::quoted(cpu)
        >> ram
        >> value)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    if (ram < 0) {
        is.setstate(std::ios::failbit);
        return is;
    }

    pc = LabPc{ std::move(inv), std::move(model), std::move(cpu), ram, value };
    return is;
}