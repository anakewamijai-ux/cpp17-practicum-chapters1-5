#include <iostream>
#include <string>
#include <array>
#include <stdexcept>
#include <cstddef>

namespace {

    // Task 5.1: Throwing std::runtime_error on negative input
    void checkNonNegative(int value) {
        if (value < 0) {
            throw std::runtime_error("Negative value is not allowed: " + std::to_string(value));
        }
    }

    // Task 5.4: Strict lexical validation (optional '+'/'-' + at least 1 digit)
    void validateLexicalFormat(const std::string& token, std::size_t elementIndex1Based) {
        const std::string prefix = "Error in element #" + std::to_string(elementIndex1Based) + ": ";

        if (token.empty()) {
            throw std::invalid_argument(prefix + "empty element.");
        }

        std::size_t pos = 0;
        if (token[0] == '+' || token[0] == '-') {
            if (token.size() == 1) {
                throw std::invalid_argument(prefix + "standalone sign without digits.");
            }
            pos = 1;
        }

        for (; pos < token.size(); ++pos) {
            if (token[pos] < '0' || token[pos] > '9') {
                throw std::invalid_argument(
                    prefix + "invalid character '" + std::string(1, token[pos]) + "'."
                );
            }
        }
    }

    // Task 5.5: Complete strict string-to-int conversion function
    int parseNumber(const std::string& token, std::size_t elementIndex1Based) {
        validateLexicalFormat(token, elementIndex1Based);

        std::size_t processed = 0;
        try {
            const int value = std::stoi(token, &processed, 10);
            if (processed != token.size()) {
                throw std::invalid_argument(
                    "Error in element #" + std::to_string(elementIndex1Based) +
                    ": unparsed trailing characters."
                );
            }
            return value;
        } catch (const std::out_of_range&) {
            throw std::out_of_range(
                "Error in element #" + std::to_string(elementIndex1Based) +
                ": number out of int range (" + token + ")."
            );
        }
    }

} // namespace

int main() {
    std::cout << "=== Task 5.1: Exception Handling ===\n";
    try {
        checkNonNegative(-5);
    } catch (const std::exception& ex) {
        std::cout << "Caught exception: " << ex.what() << '\n';
    }

    std::cout << "\n=== Tasks 5.2 & 5.3: Raw conversion inspection ===\n";
    {
        const std::array<std::string, 6> rawSamples = {"123", "-42", "+17", "0012", "12abc", "abc"};
        for (const std::string& s : rawSamples) {
            try {
                std::size_t processed = 0;
                const int val = std::stoi(s, &processed, 10);
                std::cout << "Input \"" << s << "\" -> value = " << val
                          << ", processed = " << processed << "/" << s.size() << '\n';
            } catch (const std::exception& ex) {
                std::cout << "Input \"" << s << "\" -> threw: " << ex.what() << '\n';
            }
        }
    }

    std::cout << "\n=== Tasks 5.4 & 5.5: Strict parseNumber ===\n";
    {
        const std::array<std::string, 8> testTokens = {
            "0012", "-42", "+17", "", "+", "12abc", " 10", "999999999999999"
        };
        for (std::size_t i = 0; i < testTokens.size(); ++i) {
            try {
                const int parsed = parseNumber(testTokens[i], i + 1);
                std::cout << "Token #" << (i + 1) << " (\"" << testTokens[i]
                          << "\") -> OK: " << parsed << '\n';
            } catch (const std::exception& ex) {
                std::cout << "Token #" << (i + 1) << " (\"" << testTokens[i]
                          << "\") -> " << ex.what() << '\n';
            }
        }
    }

    return 0;
}
