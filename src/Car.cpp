#include "Car.h"

#include <stdexcept>

Car::Car() : seats_(0), range_(0.0), fuel_(1.0), electric_(false) {}

Car::Car(int seats, double range, double fuel, bool electric)
    : seats_(seats), range_(range), fuel_(fuel), electric_(electric) {
    if (seats < 0 || range < 0.0 || fuel <= 0.0) {
        throw std::invalid_argument("Invalid Car parameters");
    }
}

double Car::metric() const {
    return seats_ * range_ / fuel_;
}

const char* Car::name() const {
    return "Car";
}

void Car::print(std::ostream& os) const {
    os << name() << ": seats=" << seats_
       << " range=" << range_
       << " fuel=" << fuel_
       << " electric=" << (electric_ ? 1 : 0)
       << " metric=" << metric();
}

void Car::read(std::istream& is) {
    int s = 0;
    double r = 0.0;
    double f = 0.0;
    int e = 0;

    if (!(is >> s >> r >> f >> e)) {
        return;
    }
    if (s < 0 || r < 0.0 || f <= 0.0) {
        is.setstate(std::ios::failbit);
        return;
    }

    seats_ = s;
    range_ = r;
    fuel_ = f;
    electric_ = (e != 0);
}

Transport* Car::clone() const {
    return new Car(*this);
}
