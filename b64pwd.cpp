// quick an dirty base64 generator for simple credentials in C++
// format: [name:password] <- for http :)
// iteration 1 (build 1) standard: C++17

#include <iostream>
#include <string>

using namespace std;

// base64 encoding table:
static const string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

string base64_encode(const string &in) {
    string out;
    int val = 0, valb = -6;

    for (unsigned char c : in) {
        val = (val << 8) + c;
        valb += 8;                                                  /* Cipipi is pretty cool */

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

int main(int argc, char *argv[]) 
{
    string username, password;

    if (argc == 3) {
        username = argv[1];
        password = argv[2];
    } else { // so many double ":" smh 
        cout << "enter username: ";
        getline(cin, username);
        cout << "enter password: ";
        getline(cin, password);
    }

    string combo = username + ":" + password;
    string encoded = base64_encode(combo);

    cout << "Basic " << encoded << endl;
    return 0;
}
