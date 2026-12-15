#include <iostream>
#include <vector>
#include <string>

namespace {

    // Task 4.3: Sum and negative count (passed by const reference)
    long long sumVector(const std::vector<int>& values) {
        long long total = 0;
        for (int value : values) {
            total += value;
        }
        return total;
    }

    std::size_t countNegatives(const std::vector<int>& values) {
        std::size_t count = 0;
        for (int value : values) {
            if (value < 0) {
                ++count;
            }
        }
        return count;
    }

    // Task 4.5: Return new vector containing only positive elements
    std::vector<int> getPositiveElements(const std::vector<int>& values) {
        std::vector<int> result;
        for (int value : values) {
            if (value > 0) {
                result.push_back(value);
            }
        }
        return result;
    }

    // Task 4.6: Split string into tokens preserving empty elements
    std::vector<std::string> splitTokens(const std::string& data) {
        std::vector<std::string> tokens;
        if (data.empty()) {
            return tokens;
        }

        std::size_t start = 0;
        while (true) {
            const std::size_t separator = data.find('|', start);
            if (separator == std::string::npos) {
                tokens.push_back(data.substr(start));
                break;
            }
            tokens.push_back(data.substr(start, separator - start));
            start = separator + 1;
        }
        return tokens;
    }

} // namespace

int main() {
    std::cout << "=== Tasks 4.1 & 4.2: Vector Traversal ===\n";
    std::vector<int> numbers = {8, -3, 10, 0};
    std::cout << "Vector size: " << numbers.size() << '\n';

    for (std::size_t i = 0; i < numbers.size(); ++i) {
        std::cout << "  [" << i << "] = " << numbers[i] << '\n';
    }

    for (int value : numbers) {
        std::cout << "  " << value << '\n';
    }

    std::cout << "\n=== Task 4.3: Sum & Negatives ===\n";
    {
        const std::vector<int> emptyVec;
        std::cout << "Sum (numbers): " << sumVector(numbers)
                  << ", Negatives: " << countNegatives(numbers) << '\n';
        std::cout << "Sum (empty):   " << sumVector(emptyVec)
                  << ", Negatives: " << countNegatives(emptyVec) << '\n';
    }

    std::cout << "\n=== Task 4.5: Positive Elements ===\n";
    {
        const std::vector<int> positives = getPositiveElements(numbers);
        for (int val : positives) {
            std::cout << val << ' ';
        }
        std::cout << '\n';
    }

    std::cout << "\n=== Task 4.4: Value vs Reference Loop ===\n";
    for (int value : numbers) {
        value = 0;
        (void)value;
    }
    std::cout << "After value loop, first element = " << numbers[0] << '\n';

    for (int& value : numbers) {
        value = 0;
    }
    std::cout << "After reference loop, first element = " << numbers[0] << '\n';

    std::cout << "\n=== Task 4.6: splitTokens(\"1||2|\") ===\n";
    {
        const std::vector<std::string> tokens = splitTokens("1||2|");
        std::cout << "Token count: " << tokens.size() << '\n';
        for (std::size_t i = 0; i < tokens.size(); ++i) {
            std::cout << "  Token #" << (i + 1) << ": \"" << tokens[i] << "\"\n";
        }
    }

    return 0;
}
