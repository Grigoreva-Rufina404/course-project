#pragma once

#include <stdexcept>
#include <string_view>

class InvalidGameData : public std::invalid_argument
{
public:
    explicit InvalidGameData(std::string_view message);
};