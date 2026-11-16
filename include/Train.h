#pragma once

#include "Transport.h"

class Train : public Transport {
public:
    Train();
    Train(int seats, double range, double energy, double speed);

    double metric() const override;
    const char* name() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    Transport* clone() const override;

    int seats() const { return seats_; }
    double range() const { return range_; }
    double energy() const { return energy_; }
    double speed() const { return speed_; }

    bool isHighSpeed() const { return speed_ > 200.0; }

private:
    int seats_;
    double range_;
    double energy_;
    double speed_;
};
