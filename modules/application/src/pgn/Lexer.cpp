#include "Lexer.hpp"
#include "TokenizationErrorException.hpp"

#include <cctype>
#include <optional>
#include <regex>
#include <string>
#include <string_view>

namespace
{

enum class LexerMode
{
    GAME,
    TAG
};

struct TokenRule
{
    TokenType type;
    LexerMode mode;
    std::regex pattern;
};

const std::string sanMoveRegex =
    R"(([KQRBN][a-h]?[1-8]?x?[a-h][1-8]|([a-h]x)?[a-h][1-8](=[QRBN])?|O-O-O|O-O)[+#]?)";

const std::vector<TokenRule> rules = {
    {TokenType::LSqBracket, LexerMode::GAME, std::regex(R"(\[)")},
    {TokenType::RSqBracket, LexerMode::TAG, std::regex(R"(\])")},
    {TokenType::Identifier, LexerMode::TAG, std::regex(R"([A-Za-z][A-Za-z0-9_]*)")},
    {TokenType::String, LexerMode::TAG, std::regex(R"re("([^"\\\r\n]|\\["\\])*")re")},
    {TokenType::LBracket, LexerMode::GAME, std::regex(R"(\()")},
    {TokenType::RBracket, LexerMode::GAME, std::regex(R"(\))")},
    {TokenType::Comment, LexerMode::GAME, std::regex(R"(\{[^}]*\})")},
    {TokenType::AnnotationGlyph, LexerMode::GAME, std::regex(R"(\$[0-9]+)")},
    {TokenType::Annotation, LexerMode::GAME, std::regex(R"(!!|\?\?|!\?|\?!|!|\?)")},
    {TokenType::GameResult, LexerMode::GAME, std::regex(R"(1-0|0-1|1/2-1/2|\*)")},
    {TokenType::MoveNumber, LexerMode::GAME, std::regex(R"([0-9]+\.+)")},
    {TokenType::SanMove, LexerMode::GAME, std::regex(sanMoveRegex)},
};

void consume(char c, int& line, int& column)
{
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
}

void updateMode(TokenType type, LexerMode& mode)
{
    if (type == TokenType::LSqBracket) {
        mode = LexerMode::TAG;
    } else if (type == TokenType::RSqBracket) {
        mode = LexerMode::GAME;
    }
}

bool isMoveDelimiter(char c)
{
    return std::isspace(static_cast<unsigned char>(c)) ||
           c == '!' || c == '?' || c == ')' || c == '(' || c == '{' || c == '$';
}

std::optional<Token> tryLexToken(
    std::string_view pgn,
    size_t& pos,
    int& line,
    int& column,
    LexerMode& mode,
    int tokenLine,
    int tokenColumn)
{
    for (const auto& rule : rules) {
        if (rule.mode != mode) {
            continue;
        }

        std::match_results<std::string_view::const_iterator> match;
        if (!std::regex_search(
                pgn.begin() + pos,
                pgn.end(),
                match,
                rule.pattern,
                std::regex_constants::match_continuous)) {
            continue;
        }

        for (auto it = match[0].first; it != match[0].second; ++it) {
            consume(*it, line, column);
        }
        pos += static_cast<size_t>(match[0].length());

        updateMode(rule.type, mode);
        
        if (rule.type == TokenType::SanMove && pos < pgn.size() && !isMoveDelimiter(pgn[pos])) {
            return std::nullopt; // after sanMove we can have either space or other delimeters
        }
        
        return Token{rule.type, match[0].str(), tokenLine, tokenColumn};
    }

    return std::nullopt;
}

} // namespace

std::vector<Token> tokenize(std::string_view pgn)
{
    std::vector<Token> tokens;
    int line = 1;
    int column = 1;
    size_t pos = 0;
    LexerMode mode = LexerMode::GAME;

    while (pos < pgn.size()) {
        if (std::isspace(static_cast<unsigned char>(pgn[pos]))) {
            consume(pgn[pos], line, column);
            pos++;
            continue;
        }

        const int tokenLine = line;
        const int tokenColumn = column;

        if (auto token = tryLexToken(pgn, pos, line, column, mode, tokenLine, tokenColumn)) {
            tokens.push_back(*token);
        } else {
            throw TokenizationErrorException(tokenLine, tokenColumn);
        }
    }

    tokens.push_back(Token{TokenType::End, "", line, column});
    return tokens;
}