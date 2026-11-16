#pragma once

#include <iostream>

class Transport {
public:
    static constexpr double kEps = 1e-6;

    virtual ~Transport() = default;

    virtual double metric() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual Transport* clone() const = 0;

    virtual const char* name() const { return "Transport"; }

    explicit operator double() const { return metric(); }

protected:
    Transport() = default;
    Transport(const Transport&) = default;
    Transport(Transport&&) noexcept = default;
    Transport& operator=(const Transport&) = default;
    Transport& operator=(Transport&&) noexcept = default;
};

std::ostream& operator<<(std::ostream& os, const Transport& t);
std::istream& operator>>(std::istream& is, Transport& t);

bool operator==(const Transport& lhs, const Transport& rhs);
bool operator!=(const Transport& lhs, const Transport& rhs);
