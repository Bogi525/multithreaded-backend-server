#include "parser.hpp"

#include <iostream>
#include <string>
#include <vector>

struct ParserTestCase {
    std::string input;
    CommandType expectedType;
    std::vector<std::string> expectedArgs;
};

int main() {
    const std::vector<ParserTestCase> testCases = {
        {"PING", CommandType::PING, {}},
        {"GET key", CommandType::GET, {"key"}},
        {"SET key value", CommandType::SET, {"key", "value"}},
        {"DEL key", CommandType::DEL, {"key"}},
        {"AUTH user password", CommandType::AUTH, {"user", "password"}},
        {"REGISTER user password", CommandType::REGISTER, {"user", "password"}},
        {"UNKNOWN extra", CommandType::UNKNOWN, {"extra"}},
        {" \tSET  key\tvalue\n", CommandType::SET, {"key", "value"}},
        {"", CommandType::UNKNOWN, {}},
        {" \t\n", CommandType::UNKNOWN, {}},
    };

    Parser parser;
    int failures = 0;

    for (const auto& testCase : testCases) {
        const Command actual = parser.parse(testCase.input);
        if (actual.type != testCase.expectedType || actual.args != testCase.expectedArgs) {
            std::cerr << "Failed to parse input: [" << testCase.input << "]\n";
            ++failures;
        }
    }

    if (failures != 0) {
        std::cerr << failures << " parser test(s) failed\n";
        return 1;
    }

    std::cout << "All parser tests passed\n";
    return 0;
}
