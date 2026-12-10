#include <cctype>
#include <iostream>
#include <string>
#include <vector>

std::string shout(const std::string& s) {
    std::string out;
    for (char c : s) out += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    out += "!";
    return out;
}

int wordCount(const std::string& s) {
    int count = 0;
    bool inWord = false;
    for (char c : s) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            inWord = false;
        } else if (!inWord) {
            inWord = true;
            ++count;
        }
    }
    return count;
}

bool isEven(int n) { return n % 2 == 0; }
long long squared(int n) { long long v = n; return v * v; }

struct Wrapper {
    int v;
    std::string label() const { return "W(" + std::to_string(v) + ")"; }
    int doubled() const { return v * 2; }
};

struct Minutes {
    unsigned long long value;
};

Minutes fromU32(unsigned int value) { return Minutes{value}; }

std::ostream& operator<<(std::ostream& os, const Minutes& m) {
    return os << m.value << " menit";
}

int main() {
    std::string text = "halo rust";
    std::cout << shout(text) << " (kata = " << wordCount(text) << ")\n";

    int n = 7;
    std::cout << n << " even=" << (isEven(n) ? "true" : "false")
              << ", squared=" << squared(n) << "\n";

    Wrapper wrapper{21};
    std::cout << wrapper.label() << " doubled=" << wrapper.doubled() << "\n";

    Minutes minutes = fromU32(90);
    std::cout << "from: " << minutes << "\n";
    Minutes direct = fromU32(30);
    std::cout << "direct: " << direct << "\n";
    return 0;
}
