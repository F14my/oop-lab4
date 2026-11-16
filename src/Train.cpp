#include "Train.h"

#include <stdexcept>

Train::Train() : seats_(0), range_(0.0), energy_(1.0), speed_(0.0) {}

Train::Train(int seats, double range, double energy, double speed)
    : seats_(seats), range_(range), energy_(energy), speed_(speed) {
    if (seats < 0 || range < 0.0 || energy <= 0.0 || speed < 0.0) {
        throw std::invalid_argument("Invalid Train parameters");
    }
}

double Train::metric() const {
    return seats_ * range_ / energy_;
}

const char* Train::name() const {
    return "Train";
}

void Train::print(std::ostream& os) const {
    os << name() << ": seats=" << seats_
       << " range=" << range_
       << " energy=" << energy_
       << " speed=" << speed_
       << " metric=" << metric();
}

void Train::read(std::istream& is) {
    int s = 0;
    double r = 0.0;
    double e = 0.0;
    double sp = 0.0;

    if (!(is >> s >> r >> e >> sp)) {
        return;
    }
    if (s < 0 || r < 0.0 || e <= 0.0 || sp < 0.0) {
        is.setstate(std::ios::failbit);
        return;
    }

    seats_ = s;
    range_ = r;
    energy_ = e;
    speed_ = sp;
}

Transport* Train::clone() const {
    return new Train(*this);
}
