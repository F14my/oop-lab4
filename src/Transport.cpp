#include "Transport.h"

#include <cmath>

std::ostream& operator<<(std::ostream& os, const Transport& t) {
    t.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Transport& t) {
    t.read(is);
    return is;
}

bool operator==(const Transport& lhs, const Transport& rhs) {
    return std::abs(lhs.metric() - rhs.metric()) < Transport::kEps;
}

bool operator!=(const Transport& lhs, const Transport& rhs) {
    return !(lhs == rhs);
}
