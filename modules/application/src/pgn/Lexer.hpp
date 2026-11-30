#pragma once

#include <string_view>
#include <vector>

#include "Token.hpp"

std::vector<Token> tokenize(std::string_view pgn);
