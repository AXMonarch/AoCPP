#include <fstream>
#include <array>
#include <algorithm>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
#include <utility>

int main() {
    std::ifstream file("d3.txt");
    std::vector<std::string> grid;
    std::string line;

    while (std::getline(file, line)) {
        grid.push_back(line);
    }

    std::vector<std::pair<int, int>> vertex_list;

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[i].size(); ++j) {
            if (grid[i][j] == '#') {
                vertex_list.push_back({i, j});
            }
        }
    }

    const auto is_filled = [&grid](int row, int column) {
        return row >= 0 &&
               row < grid.size() &&
               column >= 0 &&
               column < grid[row].size() &&
               grid[row][column] == '#';
    };

    std::set<std::array<std::pair<int, int>, 4>> unique_squares;

    for (std::size_t i = 0; i < vertex_list.size(); ++i) {
        for (std::size_t j = i + 1; j < vertex_list.size(); ++j) {
            auto [row1, column1] = vertex_list[i];
            auto [row2, column2] = vertex_list[j];
            int row_delta = row2 - row1;
            int column_delta = column2 - column1;

            for (int direction = -1; direction <= 1; direction += 2) {
                int perpendicular_row = -column_delta * direction;
                int perpendicular_column = row_delta * direction;
                int other1_row = row1 + perpendicular_row;
                int other1_column = column1 + perpendicular_column;
                int other2_row = row2 + perpendicular_row;
                int other2_column = column2 + perpendicular_column;

                if (is_filled(other1_row, other1_column) &&
                    is_filled(other2_row, other2_column)) {
                    std::array<std::pair<int, int>, 4> corners{{
                        {row1, column1},
                        {row2, column2},
                        {other1_row, other1_column},
                        {other2_row, other2_column}
                    }};
                    std::sort(corners.begin(), corners.end());
                    unique_squares.insert(corners);
                }
            }
        }
    }

    std::printf("Squares: %zu\n", unique_squares.size());
}