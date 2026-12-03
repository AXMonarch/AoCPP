#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <iterator>
#include <iostream>

int main() {
    std::ifstream file("d2.txt");
    std::string contents{
        std::istreambuf_iterator<char>{file},
        std::istreambuf_iterator<char>{}
    };

    std::vector<std::string> words = {"roygbv"};

    const std::string& word = words[0];

    std::map<std::pair<char, char>, int> letter_distance;

    for (std::size_t i = 0; i < word.size(); ++i) {
        for (std::size_t j = i; j < word.size(); ++j) {
            if (i == j) {
                letter_distance[{word[i], word[j]}] = 6;
            }

            else {
                letter_distance[{word[i], word[j]}] = j - i;
                letter_distance[{word[j], word[i]}] = 6 - (j - i);
            }
        }
    }

    std::map<char, int> letter_count;
    for (char ch : contents) {
        if (word.find(ch) != std::string::npos) {
            ++letter_count[ch];
        }
    }

    char start = 'r';
    int sum = 0;
    std::string rearranged;

    while (true) {
        char next = '\0';
        int max_distance = 0;

        for (const auto& [letters, distance] : letter_distance) {
            const char target = letters.second;
            if (letters.first == start &&
                letter_count[target] > 0 &&
                distance > max_distance) {
                max_distance = distance;
                next = target;
            }
        }

        if (next == '\0') {
            break;
        }

        rearranged += next;
        --letter_count[next];
        sum += max_distance;
        start = next;
    }

    printf("Total distance: %d\n", sum);
}

