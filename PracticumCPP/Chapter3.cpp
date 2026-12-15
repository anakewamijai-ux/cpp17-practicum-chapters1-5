#include <iostream>
#include <string>

namespace {

    // Task 3.1: String size and character-by-character output
    void printStringDetails(const std::string& text) {
        if (text.empty()) {
            std::cout << "String is empty (length = 0).\n";
            return;
        }

        std::cout << "Length: " << text.size() << '\n';
        for (std::size_t i = 0; i < text.size(); ++i) {
            std::cout << "  [" << i << "] = '" << text[i] << "'\n";
        }
    }

    // Task 3.2: Find first '|' delimiter
    void findFirstDelimiter(const std::string& text) {
        const std::size_t pos = text.find('|');
        if (pos != std::string::npos) {
            std::cout << "Text \"" << text << "\" -> first '|' at index " << pos << '\n';
        } else {
            std::cout << "Text \"" << text << "\" -> delimiter '|' not found\n";
        }
    }

    // Task 3.5: Find all '|' delimiters starting after previous position
    void printAllDelimiters(const std::string& text) {
        std::cout << "All '|' indices in \"" << text << "\": ";
        std::size_t start = 0;
        bool foundAny = false;

        while (true) {
            const std::size_t pos = text.find('|', start);
            if (pos == std::string::npos) {
                break;
            }
            std::cout << pos << ' ';
            foundAny = true;
            start = pos + 1;
        }

        if (!foundAny) {
            std::cout << "none";
        }
        std::cout << '\n';
    }

    // Task 3.7: Build diagnostic message using std::to_string()
    std::string buildErrorMessage(std::size_t elementIndex1Based, const std::string& reason) {
        return "Error in element #" + std::to_string(elementIndex1Based) + ": " + reason + ".";
    }

    // Task 3.6 & 3.4: Split string and print all elements (including empty ones)
    void splitAndPrintElements(const std::string& text) {
        std::cout << "Splitting \"" << text << "\":\n";
        if (text.empty()) {
            std::cout << "  (Input string is completely empty - valid empty file)\n";
            return;
        }

        std::size_t start = 0;
        std::size_t elementNumber = 1;

        while (true) {
            const std::size_t separator = text.find('|', start);
            std::size_t length = std::string::npos;
            if (separator != std::string::npos) {
                length = separator - start;
            }

            const std::string token = text.substr(start, length);
            std::cout << "  Element #" << elementNumber << ": \"" << token << "\"";
            if (token.empty()) {
                std::cout << " -> " << buildErrorMessage(elementNumber, "empty element");
            }
            std::cout << '\n';

            if (separator == std::string::npos) {
                break;
            }
            start = separator + 1;
            ++elementNumber;
        }
    }

} // namespace

int main() {
    std::cout << "=== Task 3.1: String Details ===\n";
    printStringDetails("");
    printStringDetails("12|-7");

    std::cout << "\n=== Task 3.2: Find First Delimiter ===\n";
    findFirstDelimiter("12|34");
    findFirstDelimiter("1234");
    findFirstDelimiter("|1234");
    findFirstDelimiter("1234|");

    std::cout << "\n=== Task 3.3: Extract 3 Elements ===\n";
    {
        const std::string sample = "12|-7|+5";
        const std::size_t firstSep = sample.find('|');
        const std::size_t secondSep = sample.find('|', firstSep + 1);
        std::cout << "1st: " << sample.substr(0, firstSep) << '\n';
        std::cout << "2nd: " << sample.substr(firstSep + 1, secondSep - (firstSep + 1)) << '\n';
        std::cout << "3rd: " << sample.substr(secondSep + 1) << '\n';
    }

    std::cout << "\n=== Task 3.5: All Delimiters ===\n";
    printAllDelimiters("10||20|");

    std::cout << "\n=== Tasks 3.6 & 3.7: Split & Diagnostics ===\n";
    splitAndPrintElements("10|20|30");
    splitAndPrintElements("10");
    splitAndPrintElements("|10");
    splitAndPrintElements("10|");
    splitAndPrintElements("10||20");
    splitAndPrintElements("|");

    return 0;
}
