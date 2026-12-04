#ifndef LAB5_H
#define LAB5_H

#include <string>
#include <vector>

class FileProcessor {
  public:
    static void fillBinaryFile(const std::string& filename, int count, int minVal = -100, int maxVal = 100);

    static void fillToysFile(const std::string& filename, int count);

    static void fillTextFile(const std::string& filename, int count, int perLine);

    // 1
    static int findDifferenceFirstAndMax(const std::string& filename);

    static void printBinaryFile(const std::string& filename);

    // 2
    static void fillMatrixFromFile(const std::string& filename, int** matrix, int n);

    static void processMatrixByIndexSum(int** matrix, int n);

    static void printMatrix(int** matrix, int n);

    // 3
    struct Toy {
        char name[50];
        int price;
        int minAge;
        int maxAge;
    };

    static std::vector<int> findDollPricesForAge(const std::string& filename, int age);

    // 4
    static void decreaseNumbersInFile(const std::string& inputFile, const std::string& outputFile);

    // 5
    static int findDifferenceFirstMaxText(const std::string& filename);

    static void printTextFile(const std::string& filename);

    // 6
    static void copyLinesByFirstLetter(const std::string& inputFile, const std::string& outputFile, char letter);
};

#endif // LAB5_H
