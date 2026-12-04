
#include <fstream>
#include <string>
#include <vector>
#include <iostream>

int countInstr(std::string code) {

    int min_instr = 0;
    int flag = 0;

    for (char &ch : code) {
        if (ch != '?') {
            min_instr++;
        }
    }

    if (min_instr == 0) {
        return 1;
    }

    else if (min_instr == 1) {
        return 1;
    }

    else {
        min_instr = 1;

        while (min_instr <= code.size()) {
            for (int i = 0; i < code.size(); i++) {

                if (code[i] == '?') {
                    continue;
                }

                for (int j = i; j < code.size(); j += min_instr) {

                    if (code[j] == '?') {
                        continue;
                    }

                    if (code[i] != code[j]) {
                        flag = 1;
                        break;
                    }
                }
            }

            if (flag == 1) {
                min_instr++;
                flag = 0;
            }

            else {
                return min_instr;
            }
        }

        return min_instr;
    }
}

int main() {

    std::ifstream file("d4.txt");
    std::string line;
    std::vector<std::string> barcodes;
    int sum = 0;

    while (std::getline(file, line)) {
        barcodes.push_back(line);
    }

    for (int code = 0; code < barcodes.size(); code++) {
        sum = sum + countInstr(barcodes[code]);
    }

    std::cout << "Sum : " << sum;

    return 0;
}
