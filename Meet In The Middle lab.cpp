#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static double findMedian(int* arr, int size) {
    if (size == 0) return 0;

    if (size % 2 == 1) {
        return static_cast<double>(arr[size / 2]);
    }
    else {
        return (static_cast<double>(arr[size / 2 - 1]) + static_cast<double>(arr[size / 2])) / 2.0;
    }
}

int main() {
    std::string filename;
    std::cout << "Enter the filename: ";
    std::cin >> filename;

    std::ifstream file(filename);
    if (!file) {
        std::cout << "Error: Could not open file.\n";
        return 1;
    }

    int capacity = 10;
    int size = 0;
    int* data = new int[capacity];

    std::string line;
    getline(file, line);
    std::stringstream ss(line);
    std::string value;

    while (getline(ss, value, ',')) {
        if (size == capacity) {
            capacity *= 2;
            int* newData = new int[capacity];
            for (int i = 0; i < size; i++) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
        }
        data[size++] = std::stoi(value);
    }

    double median = findMedian(data, size);
    std::cout << "The median of the dataset is " << median << std::endl;

    delete[] data;
    return 0;
}