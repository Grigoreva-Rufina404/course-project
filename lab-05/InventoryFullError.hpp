#pragma once

#include <stdexcept>

class InventoryFullError : public std::runtime_error
{
public:
    explicit InventoryFullError(const char* message)
        : std::runtime_error(message)
    {
    }
};