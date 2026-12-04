#include "Rectangle.h"

#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <stdexcept>

TEST(RectangleTest, EmptyStateDiffersFromPoint) {
    const Rectangle empty;
    EXPECT_TRUE(empty.isEmpty());
    EXPECT_EQ(empty.width(), 0);
    EXPECT_EQ(empty.height(), 0);
    EXPECT_NE(empty, Rectangle(0, 0, 0, 0));
    EXPECT_THROW(empty.vertices(), std::logic_error);
}

TEST(RectangleTest, NormalizesCoordinatesAndReturnsAllVertices) {
    const Rectangle rectangle(5, 7, -2, -3);
    const Rectangle::Vertices expected = {{{-2, -3}, {5, -3}, {5, 7}, {-2, 7}}};
    EXPECT_EQ(rectangle.vertices(), expected);
    EXPECT_EQ(rectangle.width(), 7);
    EXPECT_EQ(rectangle.height(), 10);
    EXPECT_FALSE(rectangle.isEmpty());
}

TEST(RectangleTest, CopyAndAssignmentAreIndependent) {
    const Rectangle initial(1, 2, 5, 8);
    Rectangle copied(initial);
    Rectangle assigned;
    assigned = initial;
    copied.move(2, -1);
    EXPECT_EQ(assigned, initial);
    EXPECT_EQ(copied, Rectangle(3, 1, 7, 7));
    EXPECT_NE(copied, initial);
}

TEST(RectangleTest, MovesInBothDirections) {
    Rectangle rectangle(-2, -3, 3, 4);
    rectangle.move(-5, 6);
    EXPECT_EQ(rectangle, Rectangle(-7, 3, -2, 10));
}

TEST(RectangleTest, MoveRejectsCoordinateOverflowWithoutModification) {
    const int maximum = std::numeric_limits<int>::max();
    const int minimum = std::numeric_limits<int>::min();
    Rectangle rectangle(minimum, 0, maximum, 3);
    const Rectangle previous(rectangle);
    EXPECT_THROW(rectangle.move(1, 0), std::overflow_error);
    EXPECT_THROW(rectangle.move(-1, 0), std::overflow_error);
    EXPECT_EQ(rectangle, previous);
}

TEST(RectangleTest, EmptyCannotMoveOrResize) {
    Rectangle rectangle;
    EXPECT_THROW(rectangle.move(1, 2), std::logic_error);
    EXPECT_THROW(rectangle.resize(1, 2), std::logic_error);
    EXPECT_TRUE(rectangle.isEmpty());
}

TEST(RectangleTest, ResizesFromLowerLeftCorner) {
    Rectangle rectangle(-3, 4, 2, 10);
    rectangle.resize(9, 2);
    EXPECT_EQ(rectangle, Rectangle(-3, 4, 6, 6));
    rectangle.resize(0, 0);
    EXPECT_EQ(rectangle, Rectangle(-3, 4, -3, 4));
}

TEST(RectangleTest, ResizeRejectsNegativeDimensions) {
    Rectangle rectangle(1, 2, 3, 4);
    const Rectangle previous(rectangle);
    EXPECT_THROW(rectangle.resize(-1, 2), std::invalid_argument);
    EXPECT_THROW(rectangle.resize(2, -1), std::invalid_argument);
    EXPECT_EQ(rectangle, previous);
}

TEST(RectangleTest, ResizeRejectsOverflowEvenForHugeSizes) {
    Rectangle rectangle(1, 2, 3, 4);
    const auto huge = std::numeric_limits<Rectangle::Size>::max();
    const Rectangle previous(rectangle);
    EXPECT_THROW(rectangle.resize(huge, 1), std::overflow_error);
    EXPECT_THROW(rectangle.resize(1, huge), std::overflow_error);
    EXPECT_EQ(rectangle, previous);
}

TEST(RectangleTest, WidthSupportsEntireIntRange) {
    const int maximum = std::numeric_limits<int>::max();
    const int minimum = std::numeric_limits<int>::min();
    const auto fullWidth = static_cast<Rectangle::Size>(maximum) - minimum;
    const Rectangle rectangle(minimum, minimum, maximum, maximum);
    EXPECT_EQ(rectangle.width(), fullWidth);
    EXPECT_EQ(rectangle.height(), fullWidth);
}

TEST(RectangleTest, PrefixIncrementReturnsChangedObjectByReference) {
    Rectangle rectangle(1, 2, 3, 5);
    EXPECT_EQ(&(++rectangle), &rectangle);
    EXPECT_EQ(rectangle, Rectangle(1, 2, 4, 6));
}

TEST(RectangleTest, PostfixIncrementReturnsOldValue) {
    Rectangle rectangle(1, 2, 3, 5);
    const Rectangle previous = rectangle++;
    EXPECT_EQ(previous, Rectangle(1, 2, 3, 5));
    EXPECT_EQ(rectangle, Rectangle(1, 2, 4, 6));
}

TEST(RectangleTest, PrefixDecrementReturnsChangedObjectByReference) {
    Rectangle rectangle(1, 2, 4, 6);
    EXPECT_EQ(&(--rectangle), &rectangle);
    EXPECT_EQ(rectangle, Rectangle(1, 2, 3, 5));
}

TEST(RectangleTest, PostfixDecrementReturnsOldValue) {
    Rectangle rectangle(1, 2, 4, 6);
    const Rectangle previous = rectangle--;
    EXPECT_EQ(previous, Rectangle(1, 2, 4, 6));
    EXPECT_EQ(rectangle, Rectangle(1, 2, 3, 5));
}

TEST(RectangleTest, CannotDecrementZeroWidthOrHeight) {
    Rectangle zeroWidth(1, 2, 1, 5);
    Rectangle zeroHeight(1, 2, 3, 2);
    EXPECT_THROW(--zeroWidth, std::invalid_argument);
    EXPECT_THROW(zeroHeight--, std::invalid_argument);
    EXPECT_EQ(zeroWidth, Rectangle(1, 2, 1, 5));
    EXPECT_EQ(zeroHeight, Rectangle(1, 2, 3, 2));
}

TEST(RectangleTest, BoundingRectangleIncludesBothOperands) {
    const Rectangle first(-2, 1, 4, 7);
    const Rectangle second(3, -4, 8, 5);
    EXPECT_EQ(first + second, Rectangle(-2, -4, 8, 7));
    EXPECT_EQ(first + second, second + first);
    EXPECT_EQ(first, Rectangle(-2, 1, 4, 7));
}

TEST(RectangleTest, BoundingOperationTreatsEmptyAsIdentity) {
    const Rectangle rectangle(0, 0, 3, 4);
    EXPECT_EQ(Rectangle() + rectangle, rectangle);
    EXPECT_EQ(rectangle + Rectangle(), rectangle);
    EXPECT_TRUE((Rectangle() + Rectangle()).isEmpty());
}

TEST(RectangleTest, BoundingAssignmentChangesOnlyLeftOperand) {
    Rectangle first(1, 2, 3, 4);
    const Rectangle second(6, 7, 8, 9);
    EXPECT_EQ(&(first += second), &first);
    EXPECT_EQ(first, Rectangle(1, 2, 8, 9));
    EXPECT_EQ(second, Rectangle(6, 7, 8, 9));
    first += first;
    EXPECT_EQ(first, Rectangle(1, 2, 8, 9));
}

TEST(RectangleTest, IntersectionReturnsOverlapAndIsCommutative) {
    const Rectangle first(0, 0, 4, 4);
    const Rectangle second(2, -1, 5, 3);
    EXPECT_EQ(first - second, Rectangle(2, 0, 4, 3));
    EXPECT_EQ(first - second, second - first);
    EXPECT_EQ(first, Rectangle(0, 0, 4, 4));
}

TEST(RectangleTest, IntersectionSupportsContainmentAndTouching) {
    const Rectangle first(0, 0, 4, 4);
    EXPECT_EQ(first - Rectangle(1, 1, 2, 2), Rectangle(1, 1, 2, 2));
    EXPECT_EQ(first - Rectangle(4, 1, 6, 3), Rectangle(4, 1, 4, 3));
    EXPECT_EQ(first - Rectangle(4, 4, 6, 6), Rectangle(4, 4, 4, 4));
}

TEST(RectangleTest, IntersectionReturnsEmptyForSeparatedRectangles) {
    const Rectangle rectangle(0, 0, 2, 2);
    EXPECT_TRUE((rectangle - Rectangle(3, 0, 4, 1)).isEmpty());
    EXPECT_TRUE((rectangle - Rectangle(0, 3, 1, 4)).isEmpty());
    EXPECT_TRUE((Rectangle() - rectangle).isEmpty());
    EXPECT_TRUE((rectangle - Rectangle()).isEmpty());
}

TEST(RectangleTest, IntersectionAssignmentAndSelfIntersection) {
    Rectangle first(0, 0, 4, 4);
    EXPECT_EQ(&(first -= Rectangle(2, 2, 6, 6)), &first);
    EXPECT_EQ(first, Rectangle(2, 2, 4, 4));
    first -= first;
    EXPECT_EQ(first, Rectangle(2, 2, 4, 4));
    first -= Rectangle(8, 8, 9, 9);
    EXPECT_TRUE(first.isEmpty());
}

TEST(RectangleTest, EqualityUsesNormalizedCoordinates) {
    EXPECT_EQ(Rectangle(1, 2, 3, 4), Rectangle(3, 4, 1, 2));
    EXPECT_EQ(Rectangle(), Rectangle());
    EXPECT_NE(Rectangle(1, 2, 3, 4), Rectangle(1, 2, 3, 5));
    EXPECT_NE(Rectangle(1, 2, 3, 4), Rectangle(1, 3, 3, 4));
    EXPECT_NE(Rectangle(1, 2, 3, 4), Rectangle(2, 2, 3, 4));
    EXPECT_NE(Rectangle(1, 2, 3, 4), Rectangle(1, 2, 4, 4));
}

TEST(RectangleTest, StreamRoundTripWithMultipleObjects) {
    const Rectangle original(-3, 4, 7, 8);
    std::stringstream stream;
    stream << original << ' ' << Rectangle();
    EXPECT_EQ(stream.str(), "-3 4 7 8 empty");
    Rectangle first, second = original;
    ASSERT_TRUE(stream >> first);
    ASSERT_TRUE(stream >> second);
    EXPECT_EQ(first, original);
    EXPECT_TRUE(second.isEmpty());
}

TEST(RectangleTest, InvalidStreamPreservesValue) {
    const Rectangle original(1, 2, 3, 4);
    for (const auto* text : {"1 2", "x y z w", "emptiness", "", "1 2 3 q", "999999999999 2 3 4"}) {
        Rectangle rectangle(original);
        std::istringstream input(text);
        EXPECT_FALSE(input >> rectangle);
        EXPECT_EQ(rectangle, original);
    }
}
