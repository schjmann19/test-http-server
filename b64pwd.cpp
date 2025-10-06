// quick an dirty base64 generator for simple credentials in C++
// format: [name:password] <- for http :)
// iteration 1 (build 1) standard: C++17

#include <iostream>
#include <string>

// base64 encoding table:
static const std::string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

std::string base64_encode(const std::string &in) {
    std::string out;
    int val = 0, valb = -6;

    for (unsigned char c : in) {
        val = (val << 8) + c;
        valb += 8;

        while (valb >= 0) {
            out.push_back(base64_chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }

    if (valb > -6)
        out.push_back(base64_chars[((val << 8) >> (valb + 8)) & 0x3F]);

    while (out.size() % 4)
        out.push_back('=');

    return out;
}

int main(int argc, char *argv[]) {
    std::string username, password;

    if (argc == 3) {
        username = argv[1];
        password = argv[2];
    } else { // so many double ":" smh 
        std::cout << "enter username: ";
        std::getline(std::cin, username);
        std::cout << "enter password: ";
        std::getline(std::cin, password);
    }

    std::string combo = username + ":" + password;
    std::string encoded = base64_encode(combo);

    std::cout << "Basic " << encoded << std::endl;
    return 0;
}
