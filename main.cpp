#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

long long baseToDecimal(const string& value, int base) {
    long long result = 0;
    for (size_t i = 0; i < value.length(); ++i) {
        char c = value[i];
        int digit = 0;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        result = result * base + digit;
    }
    return result;
}

int main() {
    ifstream inputFile("input1.json");
    if (!inputFile) {
        cerr << "Error: Cannot open input1.json" << endl;
        return 1;
    }

    string line;
    long long cValue = 0;

    while (getline(inputFile, line)) {
        if (line.find("\"base\"") != string::npos) {
            size_t basePos = line.find(":");
            string baseStr = line.substr(basePos + 1);
            baseStr.erase(0, baseStr.find_first_not_of(" \t\""));
            baseStr.erase(baseStr.find_first_of(",\n\r\""));

            getline(inputFile, line);
            size_t valPos = line.find(":");
            string valueStr = line.substr(valPos + 1);
            valueStr.erase(0, valueStr.find_first_not_of(" \t\""));
            valueStr.erase(valueStr.find_first_of(",\n\r\""));

            int base = atoi(baseStr.c_str());
            cValue = baseToDecimal(valueStr, base);
        }
    }

    inputFile.close();
    cout << cValue << endl;

    return 0;
}