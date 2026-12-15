#include <iostream>
#include <limits>

int main() {
    // Task 1.1 & 1.2: Input, sum, comparison, and sign check
    {
        int a = 0;
        int b = 0;
        std::cout << "[1.1 & 1.2] Enter two integers: ";
        if (!(std::cin >> a >> b)) {
            std::cerr << "Error: Invalid integer input.\n";
            return 1;
        }

        std::cout << "First number: " << a << '\n';
        std::cout << "Second number: " << b << '\n';
        std::cout << "Safe sum (long long): " << (static_cast<long long>(a) + b) << '\n';

        if (a > b) {
            std::cout << "Comparison: " << a << " > " << b << '\n';
        } else if (a < b) {
            std::cout << "Comparison: " << a << " < " << b << '\n';
        } else {
            std::cout << "Comparison: both numbers are equal\n";
        }

        if (a < 0) {
            std::cout << "First number sign: negative\n";
        } else if (a == 0) {
            std::cout << "First number sign: zero\n";
        } else {
            std::cout << "First number sign: positive\n";
        }
    }

    // Task 1.3: Character check
    {
        char c = '\0';
        std::cout << "\n[1.3] Enter a single character: ";
        std::cin >> c;
        if (c >= '0' && c <= '9') {
            std::cout << "Result: decimal digit\n";
        } else if (c == '+') {
            std::cout << "Result: '+' sign\n";
        } else if (c == '-') {
            std::cout << "Result: '-' sign\n";
        } else {
            std::cout << "Result: other symbol\n";
        }
    }

    // Task 1.5: Loop accumulation
    {
        std::size_t count = 0;
        std::cout << "\n[1.5] Enter element count (>= 0): ";
        std::cin >> count;
        long long sum1 = 0;
        int negCount = 0;
        int zeroCount = 0;
        for (std::size_t i = 0; i < count; ++i) {
            int val = 0;
            std::cin >> val;
            sum1 += val;
            if (val < 0) {
                ++negCount;
            }
            if (val == 0) {
                ++zeroCount;
            }
        }
        std::cout << "Sum: " << sum1 << ", Negatives: " << negCount << ", Zeros: " << zeroCount << '\n';
    }

    // Task 1.6: Early loop termination on 0
    {
        std::cout << "\n[1.6] Enter numbers (0 to stop): ";
        long long sum2 = 0;
        int current = 0;
        while (std::cin >> current) {
            if (current == 0) {
                break;
            }
            sum2 += current;
        }
        std::cout << "Sum before zero: " << sum2 << '\n';
    }

    // Task 1.8: int limits & overflow prevention example
    {
        std::cout << "\n[1.8] int min: " << std::numeric_limits<int>::min() << '\n';
        std::cout << "[1.8] int max: " << std::numeric_limits<int>::max() << '\n';
        constexpr long long overflowExample = static_cast<long long>(std::numeric_limits<int>::max()) + 100;

        std::cout << "[1.8] Safe addition beyond int max: " << overflowExample << '\n';
    }

    return 0;
}
