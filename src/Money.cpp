#include "Money.h"

#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <string>

std::ostream& operator<<(std::ostream& os, const Money& amount) {
    const auto saved_flags = os.flags();
    const char saved_fill = os.fill();

    const long long total = amount.totalCents();
    const bool negative = total < 0;
    const unsigned long long abs_cents =
        static_cast<unsigned long long>(negative ? -total : total);
    const unsigned long long uah = abs_cents / 100;
    const unsigned long long kop = abs_cents % 100;

    if (negative) {
        os << '-';
    }
    os << uah << '.' << std::setw(2) << std::setfill('0') << kop;

    os.flags(saved_flags);
    os.fill(saved_fill);
    return os;
}

std::istream& operator>>(std::istream& is, Money& amount) {
    std::string token;
    if (!(is >> token)) {
        return is;
    }

    // Очікуваний формат: [+-]грн або [+-]грн.коп (рівно 2 цифри після крапки)
    std::size_t pos = 0;
    bool neg = false;
    if (token[pos] == '+' || token[pos] == '-') {
        neg = (token[pos] == '-');
        ++pos;
    }
    if (pos >= token.size()) {
        is.setstate(std::ios::failbit);
        return is;
    }

    const std::size_t dot_pos = token.find('.', pos);
    long long uah = 0;
    long long kop = 0;

    try {
        if (dot_pos == std::string::npos) {
            const std::string uah_str = token.substr(pos);
            if (uah_str.empty()) {
                is.setstate(std::ios::failbit);
                return is;
            }
            std::size_t idx = 0;
            uah = std::stoll(uah_str, &idx, 10);
            if (idx != uah_str.size() || uah < 0) {
                is.setstate(std::ios::failbit);
                return is;
            }
        }
        else {
            const std::string uah_str = token.substr(pos, dot_pos - pos);
            const std::string kop_str = token.substr(dot_pos + 1);
            if (uah_str.empty() || kop_str.size() != 2) {
                is.setstate(std::ios::failbit);
                return is;
            }
            std::size_t idx1 = 0;
            std::size_t idx2 = 0;
            uah = std::stoll(uah_str, &idx1, 10);
            kop = std::stoll(kop_str, &idx2, 10);
            if (idx1 != uah_str.size() || idx2 != kop_str.size() || uah < 0 || kop < 0) {
                is.setstate(std::ios::failbit);
                return is;
            }
        }
    }
    catch (...) {
        is.setstate(std::ios::failbit);
        return is;
    }

    long long result_cents = uah * 100 + kop;
    if (neg) {
        result_cents = -result_cents;
    }

    Money parsed;
    parsed += Money(0, result_cents);
    amount = parsed;
    return is;
}