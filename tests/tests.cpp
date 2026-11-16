#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Car.h"
#include "Plane.h"
#include "Train.h"
#include "Transport.h"
#include "TransportCollection.h"

TEST(TransportTest, MetricOfThreeClasses) {
    Car car(5, 600.0, 40.0, false);
    Train train(400, 1000.0, 500.0, 250.0);
    Plane plane(180, 5000.0, 15000.0, true);

    EXPECT_NEAR(car.metric(), 75.0, Transport::kEps);
    EXPECT_NEAR(train.metric(), 800.0, Transport::kEps);
    EXPECT_NEAR(plane.metric(), 60.0, Transport::kEps);
}

TEST(TransportTest, FieldsAndName) {
    Train train(300, 900.0, 450.0, 220.0);
    const Transport& baseRef = train;

    EXPECT_STREQ(baseRef.name(), "Train");
    EXPECT_EQ(train.seats(), 300);
    EXPECT_NEAR(train.range(), 900.0, Transport::kEps);
    EXPECT_NEAR(train.energy(), 450.0, Transport::kEps);
    EXPECT_NEAR(train.speed(), 220.0, Transport::kEps);
}

TEST(TransportTest, TypeSpecificMethods) {
    Car gasCar(5, 500.0, 35.0, false);
    Car electricCar(5, 450.0, 15.0, true);
    EXPECT_FALSE(gasCar.isElectric());
    EXPECT_TRUE(electricCar.isElectric());

    Train slowTrain(400, 800.0, 400.0, 200.0);
    Train fastTrain(400, 800.0, 400.0, 250.0);
    EXPECT_FALSE(slowTrain.isHighSpeed());
    EXPECT_TRUE(fastTrain.isHighSpeed());

    Plane propPlane(50, 1200.0, 1500.0, false);
    Plane jetPlane(180, 5000.0, 12000.0, true);
    EXPECT_FALSE(propPlane.isJet());
    EXPECT_TRUE(jetPlane.isJet());
}

TEST(TransportTest, DynamicCastValidType) {
    Transport* t1 = new Car(4, 400.0, 20.0, true);
    Transport* t2 = new Train(300, 1000.0, 500.0, 240.0);
    Transport* t3 = new Plane(150, 4000.0, 10000.0, true);

    Car* car = dynamic_cast<Car*>(t1);
    Train* train = dynamic_cast<Train*>(t2);
    Plane* plane = dynamic_cast<Plane*>(t3);

    ASSERT_NE(car, nullptr);
    EXPECT_TRUE(car->isElectric());

    ASSERT_NE(train, nullptr);
    EXPECT_TRUE(train->isHighSpeed());

    ASSERT_NE(plane, nullptr);
    EXPECT_TRUE(plane->isJet());

    delete t1;
    delete t2;
    delete t3;
}

TEST(TransportTest, DynamicCastInvalidType) {
    Car car(5, 600.0, 40.0, false);
    Transport* basePtr = &car;

    EXPECT_EQ(dynamic_cast<Train*>(basePtr), nullptr);
    EXPECT_EQ(dynamic_cast<Plane*>(basePtr), nullptr);
}

TEST(TransportCollectionTest, TotalMetric) {
    TransportCollection col;
    col.add(new Car(5, 600.0, 40.0, false));
    col.add(new Train(400, 1000.0, 500.0, 250.0));
    col.add(new Plane(180, 5000.0, 15000.0, true));

    EXPECT_EQ(col.size(), 3u);
    EXPECT_NEAR(col.totalMetric(), 935.0, Transport::kEps);
}

TEST(TransportTest, StreamOutput) {
    Car car(5, 600.0, 40.0, true);
    Train train(400, 1000.0, 500.0, 250.0);
    Plane plane(180, 5000.0, 15000.0, false);

    std::ostringstream ossCar;
    ossCar << static_cast<const Transport&>(car);
    EXPECT_EQ(ossCar.str(), "Car: seats=5 range=600 fuel=40 electric=1 metric=75");

    std::ostringstream ossTrain;
    ossTrain << static_cast<const Transport&>(train);
    EXPECT_EQ(ossTrain.str(), "Train: seats=400 range=1000 energy=500 speed=250 metric=800");

    std::ostringstream ossPlane;
    ossPlane << static_cast<const Transport&>(plane);
    EXPECT_EQ(ossPlane.str(), "Plane: seats=180 range=5000 fuel=15000 jet=0 metric=60");
}

TEST(TransportTest, StreamInput) {
    Car car;
    Train train;
    Plane plane;

    Transport& carRef = car;
    Transport& trainRef = train;
    Transport& planeRef = plane;

    std::istringstream issCar("5 400 20 1");
    ASSERT_TRUE(static_cast<bool>(issCar >> carRef));
    EXPECT_NEAR(carRef.metric(), 100.0, Transport::kEps);
    EXPECT_TRUE(car.isElectric());

    std::istringstream issTrain("300 900 450 240");
    ASSERT_TRUE(static_cast<bool>(issTrain >> trainRef));
    EXPECT_NEAR(trainRef.metric(), 600.0, Transport::kEps);

    std::istringstream issPlane("150 4000 10000 0");
    ASSERT_TRUE(static_cast<bool>(issPlane >> planeRef));
    EXPECT_NEAR(planeRef.metric(), 60.0, Transport::kEps);
    EXPECT_FALSE(plane.isJet());
}

TEST(TransportTest, EqualityOperator) {
    Car car(5, 600.0, 40.0, false);
    Plane sameMetricPlane(150, 5000.0, 10000.0, true);
    Car withinEpsCar(3, 250.0, 10.0 + 1e-9, true);
    Train otherTrain(400, 1000.0, 500.0, 210.0);

    EXPECT_TRUE(car == sameMetricPlane);
    EXPECT_TRUE(car == withinEpsCar);
    EXPECT_FALSE(car != sameMetricPlane);
    EXPECT_FALSE(car == otherTrain);
    EXPECT_TRUE(car != otherTrain);
}

TEST(TransportTest, OperatorDouble) {
    Train train(250, 1000.0, 500.0, 180.0);
    const Transport& baseRef = train;

    EXPECT_NEAR(static_cast<double>(baseRef), 500.0, Transport::kEps);
}

TEST(TransportTest, BoundaryCases) {
    Car zeroSeats(0, 500.0, 30.0, false);
    Plane zeroRange(150, 0.0, 5000.0, true);
    EXPECT_NEAR(zeroSeats.metric(), 0.0, Transport::kEps);
    EXPECT_NEAR(zeroRange.metric(), 0.0, Transport::kEps);

    EXPECT_THROW(Car(-1, 500.0, 30.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, -100.0, 30.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, 500.0, 0.0, false), std::invalid_argument);
    EXPECT_THROW(Train(100, 500.0, -10.0, 120.0), std::invalid_argument);
    EXPECT_THROW(Plane(100, 2000.0, 0.0, true), std::invalid_argument);

    TransportCollection emptyCol;
    EXPECT_TRUE(emptyCol.empty());
    EXPECT_EQ(emptyCol.size(), 0u);
    EXPECT_NEAR(emptyCol.totalMetric(), 0.0, Transport::kEps);
    EXPECT_THROW(emptyCol[0], std::out_of_range);
    EXPECT_THROW(emptyCol.removeAt(0), std::out_of_range);
}

TEST(TransportCollectionTest, RuleOfFiveAndDeletion) {
    TransportCollection col;
    for (int i = 0; i < 6; ++i) {
        col.add(new Car(4, 300.0, 20.0, true));
    }
    EXPECT_EQ(col.size(), 6u);

    TransportCollection copyCol(col);
    col.removeAt(0);
    EXPECT_EQ(col.size(), 5u);
    EXPECT_EQ(copyCol.size(), 6u);

    col = copyCol;
    EXPECT_EQ(col.size(), 6u);

    TransportCollection movedCol(std::move(copyCol));
    EXPECT_EQ(copyCol.size(), 0u);
    EXPECT_EQ(movedCol.size(), 6u);

    col = std::move(movedCol);
    EXPECT_NEAR(col.totalMetric(), 360.0, Transport::kEps);
}
