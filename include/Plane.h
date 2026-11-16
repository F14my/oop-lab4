#pragma once

#include "Transport.h"

class Plane : public Transport {
public:
    Plane();
    Plane(int seats, double range, double fuel, bool jet);

    double metric() const override;
    const char* name() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    int seats() const { return seats_; }
    double range() const { return range_; }
    double fuel() const { return fuel_; }

    bool isJet() const { return jet_; }

private:
    int seats_;
    double range_;
    double fuel_;
    bool jet_;
};
