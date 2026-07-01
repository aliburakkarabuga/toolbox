// base64.cpp
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

static const std::string chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

std::string encode(const std::string& input) {
    std::string out;
    int val = 0, bits = -6;
    for (unsigned char c : input) {
        val = (val << 8) + c;
        bits += 8;
        while (bits >= 0) {
            out.push_back(chars[(val >> bits) & 0x3F]);
            bits -= 6;
        }
    }
    if (bits > -6) out.push_back(chars[((val << 8) >> (bits + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

std::string decode(const std::string& input) {
    std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[chars[i]] = i;

    std::string out;
    int val = 0, bits = -8;
    for (unsigned char c : input) {
        if (T[c] == -1) break; // padding or invalid char
        val = (val << 6) + T[c];
        bits += 6;
        if (bits >= 0) {
            out.push_back(char((val >> bits) & 0xFF));
            bits -= 8;
        }
    }
    return out;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage:\n"
                  << "  " << argv[0] << " encode \"text\"\n"
                  << "  " << argv[0] << " decode \"base64string\"\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string input;

    if (argc >= 3) {
        input = argv[2];
    } else {
        std::stringstream ss;
        ss << std::cin.rdbuf();
        input = ss.str();
    }

    if (mode == "encode") {
        std::cout << encode(input) << std::endl;
    } else if (mode == "decode") {
        std::cout << decode(input) << std::endl;
    } else {
        std::cerr << "Unknown mode: " << mode << "\n";
        return 1;
    }

    return 0;
}