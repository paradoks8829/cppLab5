#include <iostream>
#include <ctime>
#include "lab5.h"

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    int choice = 0;
    std::cout << "1 - Задание 1: разность первого и макс элементов бинарного файла" << std::endl;
    std::cout << "2 - Задание 2: матрица n x n, замена элементов, кратных сумме индексов" << std::endl;
    std::cout << "3 - Задание 3: стоимость кукол для детей 6 лет" << std::endl;
    std::cout << "4 - Задание 4: новый файл, каждый элемент -1" << std::endl;
    std::cout << "5 - Задание 5: разность первого и макс элементов текстового файла" << std::endl;
    std::cout << "6 - Задание 6: строки, начинающиеся с введённой буквы" << std::endl;
    std::cout << "Выбери задание: ";
    std::cin >> choice;

    switch (choice) {
        case 1: {
            const std::string filename = "task1.bin";

            FileProcessor::fillBinaryFile(filename, 10, -50, 50);
            FileProcessor::printBinaryFile(filename);
            int difference = FileProcessor::findDifferenceFirstAndMax(filename);
            std::cout << "Разность первого и максимального элементов: " << difference << std::endl;
            break;
        }

        case 2: {
            const std::string filename = "task2.bin";
            int n = 4;

            FileProcessor::fillBinaryFile(filename, n * n, -50, 50);
            FileProcessor::printBinaryFile(filename);

            int** matrix = new int*[n];
            for (int i = 0; i < n; ++i) {
                matrix[i] = new int[n];
            }

            FileProcessor::fillMatrixFromFile(filename, matrix, n);
            std::cout << "Матрица до обработки:" << std::endl;
            FileProcessor::printMatrix(matrix, n);

            FileProcessor::processMatrixByIndexSum(matrix, n);
            std::cout << "Матрица после обработки:" << std::endl;
            FileProcessor::printMatrix(matrix, n);

            for (int i = 0; i < n; ++i) {
                delete[] matrix[i];
            }
            delete[] matrix;
            break;
        }

        case 3: {
            const std::string filename = "task3.bin";
            const int age = 6;

            FileProcessor::fillToysFile(filename, 10);

            std::vector<int> prices = FileProcessor::findDollPricesForAge(filename, age);
            if (prices.empty()) {
                std::cout << "Кукол, подходящих детям " << age << " лет, в файле нет." << std::endl;
            } else {
                std::cout << "Стоимость кукол для детей " << age << " лет:" << std::endl;
                for (size_t i = 0; i < prices.size(); ++i) {
                    std::cout << prices[i] << " руб." << std::endl;
                }
            }
            break;
        }

        case 4: {
            const std::string inputFile = "task4_source.txt";
            const std::string outputFile = "task4_result.txt";

            FileProcessor::fillTextFile(inputFile, 8, 1);
            std::cout << "Исходный файл, ";
            FileProcessor::printTextFile(inputFile);

            FileProcessor::decreaseNumbersInFile(inputFile, outputFile);

            std::cout << "Файл результата, ";
            FileProcessor::printTextFile(outputFile);
            break;
        }

        case 5: {
            const std::string filename = "task5.txt";

            FileProcessor::fillTextFile(filename, 12, 4);
            FileProcessor::printTextFile(filename);
            int difference = FileProcessor::findDifferenceFirstMaxText(filename);
            std::cout << "Разность первого и максимального элементов: " << difference << std::endl;
            break;
        }

        case 6: {
            const std::string inputFile = "task6_source.txt";
            const std::string outputFile = "task6_result.txt";

            char letter = 0;
            std::cout << "Введи букву: ";
            std::cin >> letter;

            FileProcessor::copyLinesByFirstLetter(inputFile, outputFile, letter);
            std::cout << "Строки, начинающиеся с '" << letter << "', записаны в файл: "
                      << outputFile << std::endl;
            break;
        }

        default:
            std::cout << "Нет задания с номером " << choice << std::endl;
            break;
    }

    return 0;
}
