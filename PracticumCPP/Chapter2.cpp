#include <iostream>
#include <string>
#include <array>
#include <algorithm>

namespace {

    // Task 2.1 & 2.7: Digit check function
    bool isDigit(char symbol) {
        return symbol >= '0' && symbol <= '9';
    }

    // Task 2.2: Return maximum of two integers without global variables
    int getMax(int a, int b) {
        if (a > b) {
            return a;
        }
        return b;
    }

    // Task 2.3: Pass by value
    void changeValue(int value) {
        std::cout << "  [Inside changeValue by value] initial = " << value;
        value = 999;
        std::cout << ", modified = " << value << '\n';
    }

    // Task 2.4: Pass by reference
    void changeValueByRef(int& value) {
        value = 999;
        std::cout << "  [Inside changeValueByRef] value = " << value << '\n';
    }

    // Task 2.5 & 2.7: Print text via const reference
    void printText(const std::string& text) {
        std::cout << text << '\n';
    }

    // Task 2.6 & 2.7: Check for non-empty digit-only string
    bool isAllDigits(const std::string& str) {
        if (str.empty()) {
            return false;
        }
        return std::all_of(str.begin(), str.end(), isDigit);
    }

} // namespace

int main() {
    std::cout << "=== Task 2.1: isDigit ===\n";
    {
        constexpr std::array<char, 5> testChars = {'0', '9', 'a', '-', ' '};
        for (char c : testChars) {
            std::cout << "isDigit('" << c << "') = " << std::boolalpha << isDigit(c) << '\n';
        }
    }

    std::cout << "\n=== Task 2.2: getMax ===\n";
    std::cout << "getMax(10, 25) = " << getMax(10, 25) << '\n';
    std::cout << "getMax(42, 42) = " << getMax(42, 42) << '\n';

    std::cout << "\n=== Tasks 2.3 & 2.4: Value vs Reference ===\n";
    {
        int number = 10;
        changeValue(number);
        std::cout << "After changeValue: " << number << '\n';
        changeValueByRef(number);
        std::cout << "After changeValueByRef: " << number << '\n';
    }

    std::cout << "\n=== Task 2.5: printText ===\n";
    printText("Hello from const std::string&!");

    std::cout << "\n=== Task 2.6: isAllDigits ===\n";
    std::cout << "isAllDigits(\"12345\") = " << std::boolalpha << isAllDigits("12345") << '\n';
    std::cout << "isAllDigits(\"12a45\") = " << std::boolalpha << isAllDigits("12a45") << '\n';
    std::cout << "isAllDigits(\"\")      = " << std::boolalpha << isAllDigits("") << '\n';

    return 0;
}
