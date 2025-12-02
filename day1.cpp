#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

void readInput(std::string &file, std::vector<int> &rotations) {
    std::ifstream input{file};

    if (!input) {
        std::cerr << "File can't be opened\n";
        return;
    }

    char direction;
    int val;
    while (input >> direction >> val) {
        if 
            (direction == 'L') rotations.push_back(-val);
        else
            rotations.push_back(val);
    }

    std::cout << "Successfully read " << rotations.size() << " integers\n";
}

int count_part1(std::vector<int> &rotations) {
    int start{50};
    int counter{};

    for (int val : rotations) {
        val = val % 100;
        start += val;

        if (start > 99)
            start -= 100;
        else if (start < 0)
            start += 100;

        if (start == 0)
            counter++;
    }

    return counter;
}

int count_part2(std::vector<int> &rotations) {
    int start{50};
    int counter{};

    for (int val : rotations) {
        int end = (start + val) % 100;
        if (end < 0) end += 100;

        if (val > 0) {
            counter += val / 100;
            if (start != 0 && end < start)
                counter++;
            else if (end == 0)
                counter++;
        }
        else if (val < 0) {
            counter += (-val) / 100;
            if (start != 0 && end > start)
                counter++;
            else if (end == 0)
                counter++;
        }

        start = end;
    }

    return counter;
}

int main() {
    std::vector<int> rotations{};
    std::string file{"input1.txt"};
    readInput(file, rotations);

    int counter1 = count_part1(rotations);
    int counter2 = count_part2(rotations);

    std::cout << counter1 << "\n";
    std::cout << counter2 << "\n";

    return 0;
}