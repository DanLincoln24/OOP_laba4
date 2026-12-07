#include <gtest/gtest.h>
#include <cmath>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "sphere.cpp"
#include "cube.cpp"
#include "cone.cpp"
#include "body_collection.cpp"

namespace {
constexpr double kEps = 1e-6;
constexpr double kPi = std::numbers::pi;
}

TEST(Bodies3DMetrics, SphereVolume) {
    Sphere s(2.0);
    EXPECT_NEAR(s.metric(), 4.0 / 3.0 * kPi * 8.0, kEps);
}

TEST(Bodies3DMetrics, CubeVolume) {
    Cube c(3.0);
    EXPECT_NEAR(c.metric(), 27.0, kEps);
}

TEST(Bodies3DMetrics, ConeVolume) {
    Cone n(2.0, 4.0);
    EXPECT_NEAR(n.metric(), 1.0 / 3.0 * kPi * 4.0 * 4.0, kEps);
}

TEST(Bodies3DVariant10, SurfaceAreaAllBodies) {
    Sphere s(2.0);
    Cube c(3.0);
    Cone n(3.0, 4.0);

    EXPECT_NEAR(s.surfaceArea(), 4.0 * kPi * 4.0, kEps);
    EXPECT_NEAR(c.surfaceArea(), 6.0 * 9.0, kEps);
    EXPECT_NEAR(n.surfaceArea(), kPi * 3.0 * (3.0 + 5.0), kEps);
}

TEST(Bodies3DSpecificMethods, RadiusEdgeSlantHeight) {
    Sphere s(2.5);
    Cube c(4.0);
    Cone n(3.0, 4.0);

    EXPECT_NEAR(s.radius(), 2.5, kEps);
    EXPECT_NEAR(c.edge(), 4.0, kEps);
    EXPECT_NEAR(n.slantHeight(), 5.0, kEps);
}

TEST(Bodies3DRTTI, DynamicCastValid) {
    Base3D* b_sphere = new Sphere(2.0);
    Base3D* b_cube = new Cube(3.0);
    Base3D* b_cone = new Cone(3.0, 4.0);

    auto* sp = dynamic_cast<Sphere*>(b_sphere);
    auto* cu = dynamic_cast<Cube*>(b_cube);
    auto* co = dynamic_cast<Cone*>(b_cone);

    ASSERT_NE(sp, nullptr);
    ASSERT_NE(cu, nullptr);
    ASSERT_NE(co, nullptr);

    EXPECT_NEAR(sp->radius(), 2.0, kEps);
    EXPECT_NEAR(cu->edge(), 3.0, kEps);
    EXPECT_NEAR(co->slantHeight(), 5.0, kEps);

    delete b_sphere;
    delete b_cube;
    delete b_cone;
}

TEST(Bodies3DRTTI, DynamicCastInvalidReturnsNullptr) {
    Base3D* b_sphere = new Sphere(2.0);
    Base3D* null_body = nullptr;

    EXPECT_EQ(dynamic_cast<Cube*>(b_sphere), nullptr);
    EXPECT_EQ(dynamic_cast<Cone*>(b_sphere), nullptr);
    EXPECT_EQ(dynamic_cast<Sphere*>(null_body), nullptr);

    delete b_sphere;
}

TEST(Bodies3DCollection, PolymorphicTotalMetric) {
    BodyCollection col;
    col.add(new Sphere(2.0));
    col.add(new Cube(3.0));
    col.add(new Cone(2.0, 4.0));

    double expected = (4.0 / 3.0 * kPi * 8.0) + 27.0 + (1.0 / 3.0 * kPi * 16.0);
    EXPECT_EQ(col.size(), 3u);
    EXPECT_NEAR(col.totalMetric(), expected, kEps);
}

TEST(Bodies3DCollection, DeepCopyAndSelfAssignment) {
    BodyCollection col;
    col.add(new Sphere(2.0));
    col.add(new Cube(3.0));

    BodyCollection copied(col);
    EXPECT_EQ(copied.size(), 2u);
    EXPECT_NEAR(copied.totalMetric(), col.totalMetric(), kEps);
    EXPECT_NE(copied[0], col[0]);

    copied = copied;
    EXPECT_EQ(copied.size(), 2u);
    EXPECT_NEAR(copied.totalMetric(), col.totalMetric(), kEps);
}

TEST(Bodies3DCollection, MoveSemantics) {
    BodyCollection col;
    col.add(new Cube(4.0));
    double expected = 64.0;

    BodyCollection moved(std::move(col));
    EXPECT_EQ(moved.size(), 1u);
    EXPECT_NEAR(moved.totalMetric(), expected, kEps);
    EXPECT_EQ(col.size(), 0u);
    EXPECT_NEAR(col.totalMetric(), 0.0, kEps);
}

TEST(Bodies3DIO, StreamOutputFormat) {
    Cube c(3.0);
    std::ostringstream oss;
    oss << c;
    std::string out = oss.str();

    EXPECT_NE(out.find("Cube"), std::string::npos);
    EXPECT_NE(out.find("27"), std::string::npos);
}

TEST(Bodies3DIO, StreamInputUpdatesObject) {
    Cone n(1.0, 1.0);
    std::istringstream iss("3.0 4.0");
    iss >> n;

    EXPECT_NEAR(n.slantHeight(), 5.0, kEps);
    EXPECT_NEAR(n.metric(), 1.0 / 3.0 * kPi * 9.0 * 4.0, kEps);
}

TEST(Bodies3DOperators, DoubleConversionAndEqualityWithEps) {
    Cube c1(2.0);
    Sphere s_same_vol(std::cbrt(8.0 * 3.0 / (4.0 * kPi)));
    Cube c2(5.0);

    double d = static_cast<double>(c1);
    EXPECT_NEAR(d, 8.0, kEps);
    EXPECT_TRUE(c1 == s_same_vol);
    EXPECT_FALSE(c1 == c2);
}

TEST(Bodies3DEdgeCases, EmptyCollectionAndInvalidDimensions) {
    BodyCollection empty_col;
    EXPECT_EQ(empty_col.size(), 0u);
    EXPECT_NEAR(empty_col.totalMetric(), 0.0, kEps);

    EXPECT_THROW(Sphere(0.0), std::invalid_argument);
    EXPECT_THROW(Sphere(-2.0), std::invalid_argument);
    EXPECT_THROW(Cube(0.0), std::invalid_argument);
    EXPECT_THROW(Cube(-1.0), std::invalid_argument);
    EXPECT_THROW(Cone(2.0, -3.0), std::invalid_argument);

    Sphere s(2.0);
    std::istringstream bad_input("-5.0");
    EXPECT_THROW(s.read(bad_input), std::invalid_argument);
}