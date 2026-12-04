#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <regex>
#include <algorithm>

int main() {
    std::ifstream file("cheat_sheet.json");
    if (!file.is_open()) {
        std::cerr << "Could not open the file!\n";
        return 1;
    }

    // Stream the file buffer directly into a stringstream
    std::stringstream buffer;
    buffer << file.rdbuf();
    
    std::string payload = buffer.str();

    std::replace(payload.begin(), payload.end(), '\n', ' '); // Turns the string into a one-liner

    // Using regex, we extract the values we need in an interable form
    // const std::regex checkpoint_regex("\\\"checkpoint_id\\\"\\s*:\\s*(-?[0-9]+).*?\\\"position\\\"\\s*:\\s*\\[\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)");
    const std::regex checkpoint_regex("\\\"checkpoint_id\\\"\\s*:\\s*(-?[0-9]+).*?");
    std::sregex_iterator it(payload.begin(), payload.end(), checkpoint_regex);
    std::sregex_iterator end;

    for (; it != end; ++it) {
        const std::smatch& m = *it;
        std::cout << m[1].str() << "\n";
        std::cout << m[2].str() << "\n";
    }

    return 0;
}