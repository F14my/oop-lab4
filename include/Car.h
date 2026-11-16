#pragma once

#include "Transport.h"

class Car : public Transport {
public:
    Car();
    Car(int seats, double range, double fuel, bool electric);

    double metric() const override;
    const char* name() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    int seats() const { return seats_; }
    double range() const { return range_; }
    double fuel() const { return fuel_; }

    bool isElectric() const { return electric_; }

private:
    int seats_;
    double range_;
    double fuel_;
    bool electric_;
};
