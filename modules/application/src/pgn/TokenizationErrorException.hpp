#pragma once

#include <exception>
#include <string>

class TokenizationErrorException : public std::exception
{
public:
    TokenizationErrorException(int line, int column)
        : message_(
              "Unrecognized token at line " + std::to_string(line) + ", column " +
              std::to_string(column))
    {}

    const char* what() const noexcept override
    {
        return message_.c_str();
    }

private:
    std::string message_;
};
