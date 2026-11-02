#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

#include "core/Square.hpp"

namespace chessboard
{

TEST(fromAlgebraic, CornersOfBoard)
{
    Square expectedSquare = Square(0, 0);
    Square testSquare = Square::fromAlgebraic("a1");
    EXPECT_TRUE(testSquare == expectedSquare);

    expectedSquare = Square(0, 7);
    testSquare = Square::fromAlgebraic("a8");
    EXPECT_TRUE(testSquare == expectedSquare);

    expectedSquare = Square(7, 0);
    testSquare = Square::fromAlgebraic("h1");
    EXPECT_TRUE(testSquare == expectedSquare);

    expectedSquare = Square(7, 7);
    testSquare = Square::fromAlgebraic("h8");
    EXPECT_TRUE(testSquare == expectedSquare);
}

TEST(toAlgebraic, CornersOfBoard)
{
    Square testSquare = Square(0, 0);
    std::string testSquareString = testSquare.toAlgebraic();
    EXPECT_EQ(testSquareString, "a1");

    testSquare = Square(0, 7);
    testSquareString = testSquare.toAlgebraic();
    EXPECT_EQ(testSquareString, "a8");

    testSquare = Square(7, 0);
    testSquareString = testSquare.toAlgebraic();
    EXPECT_EQ(testSquareString, "h1");

    testSquare = Square(7, 7);
    testSquareString = testSquare.toAlgebraic();
    EXPECT_EQ(testSquareString, "h8");
}

TEST(Square, RejectsCoordinatesOutsideTheBoard)
{
    EXPECT_THROW(Square(-1, 0), std::invalid_argument);
    EXPECT_THROW(Square(0, -1), std::invalid_argument);
    EXPECT_THROW(Square(8, 0), std::invalid_argument);
    EXPECT_THROW(Square(0, 8), std::invalid_argument);
}

TEST(Square, IsOnBoard)
{
    EXPECT_TRUE(Square::isOnBoard(0, 0));
    EXPECT_TRUE(Square::isOnBoard(7, 7));
    EXPECT_FALSE(Square::isOnBoard(-1, 0));
    EXPECT_FALSE(Square::isOnBoard(0, 8));
    EXPECT_FALSE(Square::isOnBoard(8, 8));
}

TEST(fromAlgebraic, RejectsInvalidSquares)
{
    EXPECT_THROW(Square::fromAlgebraic(""), std::invalid_argument);
    EXPECT_THROW(Square::fromAlgebraic("a"), std::invalid_argument);
    EXPECT_THROW(Square::fromAlgebraic("a1x"), std::invalid_argument);
    EXPECT_THROW(Square::fromAlgebraic("i1"), std::invalid_argument);
    EXPECT_THROW(Square::fromAlgebraic("a9"), std::invalid_argument);
}

} // namespace chessboard
