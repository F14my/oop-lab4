#include "Plane.h"

#include <stdexcept>

Plane::Plane() : seats_(0), range_(0.0), fuel_(1.0), jet_(false) {}

Plane::Plane(int seats, double range, double fuel, bool jet)
    : seats_(seats), range_(range), fuel_(fuel), jet_(jet) {
    if (seats < 0 || range < 0.0 || fuel <= 0.0) {
        throw std::invalid_argument("Invalid Plane parameters");
    }
}

double Plane::metric() const {
    return seats_ * range_ / fuel_;
}

const char* Plane::name() const {
    return "Plane";
}

void Plane::print(std::ostream& os) const {
    os << name() << ": seats=" << seats_
       << " range=" << range_
       << " fuel=" << fuel_
       << " jet=" << (jet_ ? 1 : 0)
       << " metric=" << metric();
}

void Plane::read(std::istream& is) {
    int s = 0;
    double r = 0.0;
    double f = 0.0;
    int j = 0;

    if (!(is >> s >> r >> f >> j)) {
        return;
    }
    if (s < 0 || r < 0.0 || f <= 0.0) {
        is.setstate(std::ios::failbit);
        return;
    }

    seats_ = s;
    range_ = r;
    fuel_ = f;
    jet_ = (j != 0);
}

Transport* Plane::clone() const {
    return new Plane(*this);
}
