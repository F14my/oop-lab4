#include <iostream>
#include <sstream>

#include "Car.h"
#include "Plane.h"
#include "Train.h"
#include "TransportCollection.h"

int main() {
    TransportCollection fleet;
    fleet.add(new Car(5, 600.0, 40.0, false));
    fleet.add(new Car(5, 450.0, 15.0, true));
    fleet.add(new Train(400, 1000.0, 500.0, 250.0));
    fleet.add(new Plane(180, 5000.0, 12000.0, true));

    for (std::size_t i = 0; i < fleet.size(); ++i) {
        const Transport* item = fleet[i];
        std::cout << *item << '\n';

        if (const Car* car = dynamic_cast<const Car*>(item)) {
            std::cout << "  isElectric: " << car->isElectric() << '\n';
        } else if (const Train* train = dynamic_cast<const Train*>(item)) {
            std::cout << "  isHighSpeed: " << train->isHighSpeed() << '\n';
        } else if (const Plane* plane = dynamic_cast<const Plane*>(item)) {
            std::cout << "  isJet: " << plane->isJet() << '\n';
        }
    }

    std::cout << "Total metric: " << fleet.totalMetric() << '\n';

    if (*fleet[0] == *fleet[3]) {
        std::cout << "Car [0] and Plane [3] have equal efficiency: "
                  << static_cast<double>(*fleet[0]) << '\n';
    }

    Car inputCar;
    std::istringstream iss("4 500 25 1");
    iss >> inputCar;
    std::cout << "Read from stream: " << inputCar << '\n';

    return 0;
}
