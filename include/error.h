#pragma once
#include <exception>
#include <string>
#include <string_view>

// error for map placement issues
class PlacementException : public std::exception {
    private:
        std::string m_error {};
    
    public:
        PlacementException(std::string_view err) : m_error {err} {}
        const char* what() const noexcept override { return m_error.c_str(); }
};