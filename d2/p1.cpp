#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <iterator>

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

    char start = 'r';
    int sum = 0;

    for (char ch : contents) {
        sum += letter_distance[{start, ch}];
        start = ch;
    }

    printf("The sum of distances is: %d\n", sum);

    return 0;
}