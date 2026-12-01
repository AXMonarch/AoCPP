#include <fstream>
#include <map>
#include <vector>

int main() {
    std::ifstream file("p1.txt");
    std::vector<int> numList;

    int num;
    while (file >> num) {
        numList.push_back(num);
    }

    std::map<int, int> numbersMap;

    for (const int number : numList) {
        numbersMap[number]++;
    }

    std::priority_queue<std::pair<int, int>> maxHeap;
    for (const auto& pair : numbersMap) {
        maxHeap.push({pair.second, pair.first});
    }

    double product = 1.0;
    for (int i = 0; i < 3 && !maxHeap.empty(); ++i) {
        product *= maxHeap.top().second;
        maxHeap.pop();
    }

    printf("The product of the three most frequent numbers is: %.2f\n", product);

    return 0;
}