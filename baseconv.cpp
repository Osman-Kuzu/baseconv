#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

int digit_value(char digit) {
    if (digit >= '0' && digit <= '9') {
        return digit - '0';
    }
    if (digit >= 'a' && digit <= 'z') {
        return digit - 'a' + 10;
    }
    if (digit >= 'A' && digit <= 'Z') {
        return digit - 'A' + 10;
    }
    return -1;
}

char digit_character(unsigned value) {
    return value < 10 ? static_cast<char>('0' + value)
                      : static_cast<char>('a' + value - 10);
}

void validate_base(unsigned base) {
    if (base < 2 || base > 36) {
        throw std::invalid_argument("base must be between 2 and 36");
    }
}

} // namespace

inline std::string convert(const std::string& value, unsigned from_base,
                           unsigned to_base) {
    validate_base(from_base);
    validate_base(to_base);
    if (value.empty()) {
        throw std::invalid_argument("value cannot be empty");
    }

    std::uint64_t number = 0;
    for (char digit : value) {
        const int current = digit_value(digit);
        if (current < 0 || static_cast<unsigned>(current) >= from_base) {
            throw std::invalid_argument("invalid digit for source base");
        }
        const auto base = static_cast<std::uint64_t>(from_base);
        if (number > (std::numeric_limits<std::uint64_t>::max() -
                      static_cast<unsigned>(current)) /
                         base) {
            throw std::overflow_error("value exceeds unsigned long long");
        }
        number = number * base + static_cast<unsigned>(current);
    }

    if (number == 0) {
        return "0";
    }

    std::string result;
    const auto base = static_cast<std::uint64_t>(to_base);
    while (number != 0) {
        result.push_back(digit_character(static_cast<unsigned>(number % base)));
        number /= base;
    }
    return std::string(result.rbegin(), result.rend());
}

#ifndef BASECONV_TEST
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: baseconv <value> <fromBase> <toBase>\n";
        return 2;
    }

    try {
        std::string from_text(argv[2]);
        std::string to_text(argv[3]);
        std::size_t from_position = 0;
        std::size_t to_position = 0;
        const unsigned long from = std::stoul(from_text, &from_position);
        const unsigned long to = std::stoul(to_text, &to_position);
        if (from_position != from_text.size() || to_position != to_text.size()) {
            throw std::invalid_argument("base must be an integer");
        }
        if (from > 36 || to > 36) {
            throw std::invalid_argument("base must be between 2 and 36");
        }
        std::cout << convert(argv[1], static_cast<unsigned>(from),
                             static_cast<unsigned>(to))
                  << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
#endif
