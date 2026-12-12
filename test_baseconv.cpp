#include <cassert>
#include <stdexcept>
#include <string>

#include "baseconv.cpp"

int main() {
    assert(convert("ff", 16, 10) == "255");
    assert(convert("255", 10, 2) == "11111111");
    assert(convert("0000", 2, 36) == "0");
    assert(convert("Z", 36, 10) == "35");
    assert(convert("18446744073709551615", 10, 10) == "18446744073709551615");

    bool rejected = false;
    try {
        convert("2", 2, 10);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);

    rejected = false;
    try {
        convert("18446744073709551616", 10, 10);
    } catch (const std::overflow_error&) {
        rejected = true;
    }
    assert(rejected);

    const std::string value = "1234567890abcdef";
    assert(convert(convert(value, 16, 7), 7, 16) == value);
}
