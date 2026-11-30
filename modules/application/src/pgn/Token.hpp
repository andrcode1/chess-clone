#pragma once

#include <string>

enum class TokenType
{
    LSqBracket,
    RSqBracket,
    Identifier,
    String,
    SanMove,
    LBracket,
    RBracket,
    MoveNumber,
    Comment,
    Annotation,
    AnnotationGlyph,
    GameResult,
    End
};

struct Token
{
    TokenType type;
    std::string payload;
    int line;
    int column;
};
