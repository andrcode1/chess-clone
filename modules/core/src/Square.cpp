#include "core/Square.hpp"

#include <stdexcept>

namespace chessboard
{
Square Square::fromAlgebraic(const std::string& algebraicForm)
{
    if (algebraicForm.size() != 2) {
        throw std::invalid_argument("Algebraic square must be two characters");
    }

    int file = algebraicForm[0] - 'a';
    int rank = algebraicForm[1] - '1';
    if (!isOnBoard(file, rank)) {
        throw std::invalid_argument("Algebraic square is outside the board");
    }

    return Square(file, rank);
}
std::string Square::toAlgebraic() const
{
    static const char files[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    return std::string(1, files[file_]) + std::to_string(rank_ + 1);
}
} // namespace chessboard