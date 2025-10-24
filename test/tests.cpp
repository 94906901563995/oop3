#include <gtest/gtest.h>
#include <sstream>

#include "../include/point.h"
#include "../include/triangle.h"
#include "../include/rectangle.h"
#include "../include/square.h"
#include "../include/figure.h"

TEST(PointTest, OpsAndIO) {
    Point a(1, 2), b(3, 4);
    Point c = a + b;
    Point d = b - a;

    EXPECT_DOUBLE_EQ(c.x_, 4);
    EXPECT_DOUBLE_EQ(c.y_, 6);
    EXPECT_DOUBLE_EQ(d.x_, 2);
    EXPECT_DOUBLE_EQ(d.y_, 2);

    EXPECT_TRUE(a == Point(1, 2));
    EXPECT_TRUE(a != b);

    std::istringstream iss("10 20");
    Point p;
    iss >> p;
    EXPECT_DOUBLE_EQ(p.x_, 10);
    EXPECT_DOUBLE_EQ(p.y_, 20);

    std::ostringstream oss;
    oss << p;
    EXPECT_EQ(oss.str(), "(10, 20)");
}

TEST(TriangleTest, AreaAndCenter) {
    Triangle t(Point(0,0), Point(3,0), Point(0,3));
    Point c = t.get_center();
    EXPECT_DOUBLE_EQ(c.x_, 1.0);
    EXPECT_DOUBLE_EQ(c.y_, 1.0);

    double s = static_cast<double>(t);
    EXPECT_DOUBLE_EQ(s, 4.5);
}

TEST(TriangleTest, EqualityAndAssign) {
    Triangle t1(Point(0,0), Point(1,0), Point(0,1));
    Triangle t2 = t1;
    EXPECT_TRUE(t1 == t2);

    Triangle t3;
    t3 = t1;
    EXPECT_TRUE(t3 == t1);

    Triangle t4(Point(0,0), Point(2,0), Point(0,2));
    t3 = std::move(t4);
    EXPECT_TRUE(t3 == Triangle(Point(0,0), Point(2,0), Point(0,2)));
}

TEST(RectangleTest, AreaRectangleAndCenter) {
    Rectangle r(Point(0,0), Point(4,0), Point(4,2), Point(0,2));
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 8.0);
    Point c = r.get_center();
    EXPECT_DOUBLE_EQ(c.x_, 2.0);
    EXPECT_DOUBLE_EQ(c.y_, 1.0);
}

TEST(RectangleTest, EqualityAndAssign) {
    Rectangle r1(Point(0,0), Point(4,0), Point(4,2), Point(0,2));
    Rectangle r2 = r1;
    EXPECT_TRUE(r1 == r2);

    Rectangle r3;
    r3 = r1;
    EXPECT_TRUE(r3 == r1);

    Rectangle r4(Point(1,1), Point(5,1), Point(5,3), Point(1,3));
    r3 = std::move(r4);
    EXPECT_TRUE(r3 == Rectangle(Point(1,1), Point(5,1), Point(5,3), Point(1,3)));
}

TEST(SquareTest, IsSquareAndArea) {
    Square s(Point(0,0), Point(1,0), Point(1,1), Point(0,1));
    EXPECT_DOUBLE_EQ(static_cast<double>(s), 1.0);
    Point c = s.get_center();
    EXPECT_DOUBLE_EQ(c.x_, 0.5);
    EXPECT_DOUBLE_EQ(c.y_, 0.5);

    Square s2(Point(0,0), Point(1,0), Point(1,1), Point(0,1));
    EXPECT_TRUE(s == s2);
}

TEST(SquareTest, IOParsesThroughRectangleOperators) {
    std::istringstream iss("0 0  2 0  2 2  0 2");
    Square s;
    iss >> s;
    EXPECT_DOUBLE_EQ(static_cast<double>(s), 4.0);

    std::ostringstream oss;
    oss << s;
    EXPECT_EQ(oss.str(), "(0, 0) (2, 0) (2, 2) (0, 2)");
}

TEST(FigureVectorTest, PushGetRemoveAndTotalArea) {
    FigureVector fv;

    Triangle t(Point(0,0), Point(3,0), Point(0,3));
    Rectangle r(Point(0,0), Point(4,0), Point(4,2), Point(0,2));
    Square s(Point(0,0), Point(1,0), Point(1,1), Point(0,1));  

    fv.push_back(&t);
    fv.push_back(&r);
    fv.push_back(&s);

    ASSERT_EQ(fv.size(), 3);

    const Figure* f0 = fv.get(0);
    const Figure* f1 = fv.get(1);
    const Figure* f2 = fv.get(2);

    EXPECT_DOUBLE_EQ(static_cast<double>(*f0), 4.5);
    EXPECT_DOUBLE_EQ(static_cast<double>(*f1), 8.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(*f2), 1.0);

    double total = static_cast<double>(*f0) + static_cast<double>(*f1) + static_cast<double>(*f2);
    EXPECT_DOUBLE_EQ(total, 13.5);

    fv.remove(1);
    ASSERT_EQ(fv.size(), 2);

    const Figure* nf0 = fv.get(0);
    const Figure* nf1 = fv.get(1);
    EXPECT_DOUBLE_EQ(static_cast<double>(*nf0), 4.5);
    EXPECT_DOUBLE_EQ(static_cast<double>(*nf1), 1.0);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
