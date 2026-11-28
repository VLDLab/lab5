#pragma once

#include <iosfwd>
#include <cstdlib>

class Money {
public:
    constexpr Money() noexcept = default;
    constexpr Money(long long hryvnias, long long kopecks) noexcept
        : cents_(hryvnias * 100 + kopecks) {
    }

    [[nodiscard]] constexpr long long totalCents() const noexcept { return cents_; }
    [[nodiscard]] constexpr long long hryvnias() const noexcept { return cents_ / 100; }
    [[nodiscard]] constexpr long long kopecks() const noexcept {
        const long long rem = cents_ % 100;
        return rem < 0 ? -rem : rem;
    }

    // Унарний мінус як член класу
    [[nodiscard]] constexpr Money operator-() const noexcept {
        Money res;
        res.cents_ = -cents_;
        return res;
    }

    // Канонічні складені присвоєння — єдине місце з базовою логікою
    Money& operator+=(const Money& other) noexcept {
        cents_ += other.cents_;
        return *this;
    }

    Money& operator-=(const Money& other) noexcept {
        cents_ -= other.cents_;
        return *this;
    }

    Money& operator*=(int factor) noexcept {
        cents_ *= static_cast<long long>(factor);
        return *this;
    }

private:
    long long cents_ = 0;
};

// Бінарні арифметичні оператори як вільні inline-функції (3 рядки кожен)
inline Money operator+(Money lhs, const Money& rhs) noexcept {
    lhs += rhs;
    return lhs;
}

inline Money operator-(Money lhs, const Money& rhs) noexcept {
    lhs -= rhs;
    return lhs;
}

inline Money operator*(Money lhs, int factor) noexcept {
    lhs *= factor;
    return lhs;
}

inline Money operator*(int factor, Money rhs) noexcept {
    rhs *= factor;
    return rhs;
}

// Шість операторів порівняння через == та <
inline bool operator==(const Money& lhs, const Money& rhs) noexcept {
    return lhs.totalCents() == rhs.totalCents();
}

inline bool operator!=(const Money& lhs, const Money& rhs) noexcept {
    return !(lhs == rhs);
}

inline bool operator<(const Money& lhs, const Money& rhs) noexcept {
    return lhs.totalCents() < rhs.totalCents();
}

inline bool operator>(const Money& lhs, const Money& rhs) noexcept {
    return rhs < lhs;
}

inline bool operator<=(const Money& lhs, const Money& rhs) noexcept {
    return !(rhs < lhs);
}

inline bool operator>=(const Money& lhs, const Money& rhs) noexcept {
    return !(lhs < rhs);
}

std::ostream& operator<<(std::ostream& os, const Money& amount);
std::istream& operator>>(std::istream& is, Money& amount);