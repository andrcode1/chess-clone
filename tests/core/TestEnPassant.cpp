#include <gtest/gtest.h>
#include <string>

#include "core/api/Move.hpp"
#include "core/api/Position.hpp"

namespace chessboard
{

TEST(EnPassant, WhiteCaptureRemovesPassedPawn)
{
    Position position;
    /*
     * 8  r n b q k b n r
     * 7  p p p . p p p p
     * 6  . . . . . . . .
     * 5  . . . p P . . .
     * 4  . . . . . . . .
     * 3  . . . . . . . .
     * 2  P P P P . P P P
     * 1  R N B Q K B N R
     *    a b c d e f g h
     */
    position.setFromFEN("rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 2");

    Position afterCapture = position.makeMove(Move(Square(4, 4), Square(3, 5), PieceType::PAWN));

    EXPECT_EQ(afterCapture.getPieceAt(Square(3, 5)), Piece::W_PAWN);
    EXPECT_EQ(afterCapture.getPieceAt(Square(4, 4)), Piece::NO_PIECE);
    EXPECT_EQ(afterCapture.getPieceAt(Square(3, 4)), Piece::NO_PIECE);
    EXPECT_FALSE(afterCapture.getEnPassantTarget().has_value());
    /*
     * 8  r n b q k b n r
     * 7  p p p . p p p p
     * 6  . . . P . . . .
     * 5  . . . . . . . .
     * 4  . . . . . . . .
     * 3  . . . . . . . .
     * 2  P P P P . P P P
     * 1  R N B Q K B N R
     *    a b c d e f g h
     */
    EXPECT_EQ(afterCapture.getFEN(), "rnbqkbnr/ppp1pppp/3P4/8/8/8/PPPP1PPP/RNBQKBNR b KQkq - 0 2");
}

} // namespace chessboard
