#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

long long apply_instruction(long long value, const string& instruction) {

    if (instruction == "oct") {
        if (value == 0) return 0;

        string result;
        while (value > 0) {
            result += to_string(value % 8);
            value /= 8;
        }

        reverse(result.begin(), result.end());
        return stoll(result);
    }

    if (instruction == "bksp") {
        return value / 10;
    }

    if (instruction[0] == '*') {
        return value * stoll(instruction.substr(1));
    }

    if (instruction[0] == '/') {
        return value / stoll(instruction.substr(1));
    }

    if (instruction.find("->") != string::npos) {
        int from = instruction[0] - '0';
        int to = instruction[3] - '0';

        string digits = to_string(value);

        for (char& digit : digits) {
            if (digit - '0' == from) {
                digit = '0' + to;
            }
        }

        return stoll(digits);
    }

    int digit = stoi(instruction);

    if (value == 0) return digit;

    return value * 10 + digit;
}


void calculator(
    long long value,
    const vector<string>& instruction_set,
    set<long long>& unique_sums,
    int depth = 0
) {

    if (depth == 3) return;

    for (const auto& instruction : instruction_set) {

        long long next = apply_instruction(value, instruction);

        unique_sums.insert(next);

        calculator(next, instruction_set, unique_sums, depth + 1);
    }
}


int main() {

    ifstream file("d5.txt");

    vector<string> instruction_set;
    string line;

    while (getline(file, line)) {

        line.erase(remove_if(line.begin(), line.end(),
            [](unsigned char c) { return c == '[' || c == ']' || isspace(c); }),
            line.end());

        stringstream ss(line);
        string instruction;

        while (getline(ss, instruction, ',')) {
            if (!instruction.empty()) {
                instruction_set.push_back(instruction);
            }
        }
    }

    set<long long> unique_sums;

    unique_sums.insert(0);

    calculator(0, instruction_set, unique_sums);

    long long total = 0;

    for (long long value : unique_sums) {
        total += value;
    }

    cout << total << '\n';

    return 0;
}
