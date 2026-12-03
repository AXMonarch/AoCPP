#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

int main() {
    std::ifstream file("d3.txt");
    std::vector<std::string> grid;
    std::string line;

    while (std::getline(file, line)) {
        grid.push_back(line);
    }

    std::vector<std::pair<int, int>> vertex_list;
    int squares = 0;
    int side_size = 1;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == '#') {
                vertex_list.push_back({i, j});
            }
        }
    }

    while (side_size < grid.size()) {
        for (const auto &vertex : vertex_list) {
            if (vertex.first + side_size < grid.size() && vertex.second + side_size < grid.size()) {
                if (std::find(vertex_list.begin(), vertex_list.end(), std::pair<int, int>{vertex.first + side_size, vertex.second}) != vertex_list.end()) {
                    if (std::find(vertex_list.begin(), vertex_list.end(), std::pair<int, int>{vertex.first, vertex.second + side_size}) != vertex_list.end()) {
                        if (std::find(vertex_list.begin(), vertex_list.end(), std::pair<int, int>{vertex.first + side_size, vertex.second + side_size}) != vertex_list.end()) {
                            squares++;
                        }
                    }
                }
            }

            else {
                continue;
            }
        }

        side_size++;
    }

    printf("Squares : %d", squares);
    
}