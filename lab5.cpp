#include "lab5.h"

#include <fstream>
#include <iostream>
#include <cstdlib>
#include <climits>

// рандомайзер для 1 и 2
void FileProcessor::fillBinaryFile(const std::string& filename, int count, int minVal, int maxVal) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
        return;
    }

    for (int i = 0; i < count; ++i) {
        int num = minVal + rand() % (maxVal - minVal + 1);
        outFile.write(reinterpret_cast<const char*>(&num), sizeof(int));
    }

    outFile.close();
}

// 3
void FileProcessor::fillToysFile(const std::string& filename, int count) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
        return;
    }

    Toy toys[] = {
        {"Кукла Барби", 1500, 3, 10},
        {"Кукла Маша", 1200, 5, 8},
        {"Конструктор", 2000, 5, 12},
        {"Мяч", 500, 1, 6},
        {"Кукла Алиса", 900, 4, 7}
    };

    for (int i = 0; i < count; ++i) {
        Toy t = toys[i % 5];
        outFile.write(reinterpret_cast<const char*>(&t), sizeof(Toy));
    }

    outFile.close();
}

// рандомайзер для 4 и 5
void FileProcessor::fillTextFile(const std::string& filename, int count, int perLine) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
        return;
    }

    for (int i = 0; i < count; ++i) {
        int num = rand() % 100;
        if (rand() % 2 == 0) {
            num = -num;
        }
        outFile << num;
        if ((i + 1) % perLine == 0 || i == count - 1) {
            outFile << '\n';
        } else {
            outFile << ' ';
        }
    }

    outFile.close();
}

// 1
int FileProcessor::findDifferenceFirstAndMax(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return 0;
    }

    int firstElement = 0;
    int currentElement = 0;
    int maxElement = INT_MIN;
    bool isFirst = true;

    while (inFile.read(reinterpret_cast<char*>(&currentElement), sizeof(int))) {
        if (isFirst) {
            firstElement = currentElement;
            isFirst = false;
        }
        if (currentElement > maxElement) {
            maxElement = currentElement;
        }
    }

    inFile.close();

    if (isFirst) {
        std::cerr << "Файл пуст: " << filename << std::endl;
        return 0;
    }

    return firstElement - maxElement;
}

void FileProcessor::printBinaryFile(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return;
    }

    std::cout << "Содержимое файла: ";

    int value = 0;
    while (inFile.read(reinterpret_cast<char*>(&value), sizeof(int))) {
        std::cout << value << ' ';
    }
    std::cout << std::endl;

    inFile.close();
}

// 2
void FileProcessor::fillMatrixFromFile(const std::string& filename, int** matrix, int n) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return;
    }

    int value = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (inFile.read(reinterpret_cast<char*>(&value), sizeof(int))) {
                matrix[i][j] = value;
            } else {
                matrix[i][j] = 0;
            }
        }
    }

    inFile.close();
}

void FileProcessor::processMatrixByIndexSum(int** matrix, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int sumIndices = i + j;
            if (sumIndices != 0 && matrix[i][j] % sumIndices == 0) {
                matrix[i][j] = matrix[i][j] / sumIndices;
            }
        }
    }
}

void FileProcessor::printMatrix(int** matrix, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << matrix[i][j] << '\t';
        }
        std::cout << '\n';
    }
}

// 3
std::vector<int> FileProcessor::findDollPricesForAge(const std::string& filename, int age) {
    std::vector<int> prices;

    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return prices;
    }

    Toy t;
    while (inFile.read(reinterpret_cast<char*>(&t), sizeof(Toy))) {
        bool isDoll = std::string(t.name).find("Кукла") != std::string::npos;
        bool fitsAge = t.minAge <= age && age <= t.maxAge;
        if (isDoll && fitsAge) {
            prices.push_back(t.price);
        }
    }

    inFile.close();
    return prices;
}

// 4
void FileProcessor::decreaseNumbersInFile(const std::string& inputFile, const std::string& outputFile) {
    std::ifstream inFile(inputFile);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << inputFile << std::endl;
        return;
    }

    std::ofstream outFile(outputFile);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи: " << outputFile << std::endl;
        inFile.close();
        return;
    }

    int num = 0;
    while (inFile >> num) {
        outFile << (num - 1) << '\n';
    }

    inFile.close();
    outFile.close();
}

// 5
int FileProcessor::findDifferenceFirstMaxText(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return 0;
    }

    int first = 0;
    int current = 0;
    int maxElement = INT_MIN;
    bool isFirst = true;

    while (inFile >> current) {
        if (isFirst) {
            first = current;
            isFirst = false;
        }
        if (current > maxElement) {
            maxElement = current;
        }
    }

    inFile.close();

    if (isFirst) {
        std::cerr << "Файл пуст: " << filename << std::endl;
        return 0;
    }

    return first - maxElement;
}

void FileProcessor::printTextFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
        return;
    }

    std::cout << "Содержимое файла: " << std::endl;

    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << line << std::endl;
    }

    inFile.close();
}

// 6
void FileProcessor::copyLinesByFirstLetter(const std::string& inputFile, const std::string& outputFile, char letter) {
    std::ifstream inFile(inputFile);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения: " << inputFile << std::endl;
        return;
    }

    std::ofstream outFile(outputFile);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи: " << outputFile << std::endl;
        inFile.close();
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty() && line[0] == letter) {
            outFile << line << '\n';
        }
    }

    inFile.close();
    outFile.close();
}
