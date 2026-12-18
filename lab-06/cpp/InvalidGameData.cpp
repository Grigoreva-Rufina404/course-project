#include "InvalidGameData.hpp"

#include <string>

InvalidGameData::InvalidGameData(std::string_view message)
    : std::invalid_argument{ std::string{message} }
{
}