# C++17 Programming Practicum: From String Processing to Binary Search Tree

Solutions for the first-year C++17 practicum exercises (*Chapters 1–5*), implementing input validation, string tokenization, exception handling, and strict numeric parsing.

## Requirements & Build Standards
- **Language Standard:** C++17 (`-std=c++17`)
- **Compiler Flags:** `-Wall -Wextra -Wpedantic` (zero warnings)
- **Namespace Policy:** Explicit `std::` qualification throughout all files

### Manual Compilation Example (GCC/Clang)
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o program
./program
```

## Repository Structure
- `CMakeLists.txt` — CMake configuration enforcing ISO C++17 and strict compiler warnings.
- `main.cpp` — Active executable test suite (currently running Chapter 5).
- `chapter1.cpp` — **Basic Types, Expressions, Conditions & Loops** (Tasks 1.1–1.8): I/O, sign checks, ASCII digit validation, loop accumulation, and `int` overflow prevention using `static_cast<long long>`.
- `chapter2.cpp` — **Functions, References & Argument Passing** (Tasks 2.1–2.7): `isDigit`, `getMax`, pass-by-value vs. pass-by-reference (`&`), `const std::string&`, early returns, and function contracts.
- `Chapter1.cpp` — **Strings & Element Extraction** (Tasks 3.1–3.8): Delimiter search (`|`), `substr()`, `std::string::npos` handling, diagnostic formatting with `std::to_string()`, and empty element preservation.
- `chapter4.cpp` — **Vectors & Sequence Processing** (Tasks 4.1–4.7): `std::vector` traversal, filtering, reference modification, and `splitTokens()`.
- `chapter5.cpp` — **Exceptions & Strict Number Conversion** (Tasks 5.1–5.5): Lexical validation, `std::stoi()` character count verification, `std::invalid_argument`, `std::out_of_range`, and `parseNumber()`.

## Core Function Contracts

### `std::vector<std::string> splitTokens(const std::string& data)`
- **Purpose:** Splits a `|`-delimited string into individual string tokens without dropping empty elements.
- **Parameters:** `data` (`const std::string&`) — raw input content.
- **Return Value:** Empty `std::vector<std::string>` if `data` is empty; otherwise a vector containing all separated tokens (e.g., `"1||2|"` produces `{"1", "", "2", ""}`).
- **Constraints:** Does not allocate dynamic raw memory; preserves exact element order.

### `int parseNumber(const std::string& token, std::size_t elementIndex1Based)`
- **Purpose:** Strictly validates the lexical format of a single token and converts it to a 32-bit signed `int`.
- **Parameters:**
  - `token` (`const std::string&`) — single element extracted between `|` delimiters.
  - `elementIndex1Based` (`std::size_t`) — 1-based element index used for diagnostic error messages.
- **Return Value:** Parsed `int` value (leading zeros such as `"0012"` are permitted).
- **Exceptions:**
  - `std::invalid_argument` — thrown on empty tokens, standalone signs (`"+"`, `"-"`), whitespace, or non-digit characters (`"12abc"`).
  - `std::out_of_range` — thrown when the numeric value exceeds `std::numeric_limits<int>::min()` or `max()`.

## Test Cases Covered
- **Valid Inputs:** `"0012"`, `"-42"`, `"+17"`, `"10|20|30"`
- **Boundary Inputs:** Empty string `""` (valid empty file), `std::numeric_limits<int>::min()`, `std::numeric_limits<int>::max()`, single element without delimiter `"10"`
- **Invalid Inputs:** Empty elements (`"|10"`, `"10|"`, `"10||20"`, `"|"`), standalone signs (`"+"`), trailing characters (`"12abc"`), whitespace (`" 10"`), integer overflow (`"999999999999999"`)
