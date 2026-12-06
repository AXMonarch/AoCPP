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

    long long next = value;

    if (instruction == "oct") {
        if (value == 0) return 0;

        string result;
        long long n = value;

        while (n > 0) {
            result += to_string(n % 8);
            n /= 8;
        }

        reverse(result.begin(), result.end());
        next = stoll(result);
    }

    else if (instruction == "bksp") {
        next = value / 10;
    }

    else if (instruction[0] == '*') {
        long long factor = stoll(instruction.substr(1));

        if (factor != 0 && value > 9999 / factor)
            return value;

        next = value * factor;
    }

    else if (instruction[0] == '/') {
        next = value / stoll(instruction.substr(1));
    }

    else if (instruction.find("->") != string::npos) {
        int from = instruction[0] - '0';
        int to = instruction[3] - '0';

        string digits = to_string(value);

        for (char& digit : digits) {
            if (digit - '0' == from)
                digit = '0' + to;
        }

        next = stoll(digits);
    }

    else {
        int digit = stoi(instruction);

        if (value == 0)
            next = digit;
        else {
            if (value > (9999 - digit) / 10)
                return value;

            next = value * 10 + digit;
        }
    }

    if (next > 9999)
        return value;

    return next;
}


void calculator(
    long long value,
    const vector<string>& instruction_set,
    set<long long>& unique_sums,
    set<long long>& visited_values
) {
    
    if (!visited_values.insert(value).second)
        return;

    unique_sums.insert(value);

    for (const auto& instruction : instruction_set) {

        long long next = apply_instruction(value, instruction);

        calculator(next, instruction_set, unique_sums, visited_values);
    }
}


int main() {

    ifstream file("d5.txt");

    if (!file) {
        cerr << "Could not open input file\n";
        return 1;
    }

    vector<string> instruction_set;
    string line;

    while (getline(file, line)) {

        line.erase(
            remove_if(line.begin(), line.end(),
                [](unsigned char c) {
                    return c == '[' || c == ']' || isspace(c);
                }),
            line.end()
        );

        stringstream ss(line);
        string instruction;

        while (getline(ss, instruction, ',')) {
            if (!instruction.empty())
                instruction_set.push_back(instruction);
        }
    }

    set<long long> unique_sums;
    set<long long> visited_values;

    calculator(0, instruction_set, unique_sums, visited_values);

    long long total = 0;

    for (long long value : unique_sums)
        total += value;

    cout << total << '\n';

    return 0;
}
