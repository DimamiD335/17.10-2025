#include <iostream>
#include <fstream>
#include <string>

struct Address {
    std::string city;
    std::string street;
    std::string house;
    std::string apartment;
};

int main() {
    // Открываем файл для чтения
    std::ifstream inputFile("in.txt");
    if (!inputFile.is_open()) {
        std::cerr << "Не удалось открыть файл" << std::endl;
        return 1;
    }

    // Читаем количество адресов
    int numAddresses;
    inputFile >> numAddresses;

    // Пропускаем символ новой строки после числа
    inputFile.ignore();

    // Создаем массив адресов
    Address* addresses = new Address[numAddresses];

    // Читаем адреса из файла
    for (int i = 0; i < numAddresses; ++i) {
        std::getline(inputFile, addresses[i].city);
        std::getline(inputFile, addresses[i].street);
        std::getline(inputFile, addresses[i].house);
        std::getline(inputFile, addresses[i].apartment);
    }

    inputFile.close();

    // Сортируем адреса по названию города 
    for (int i = 0; i < numAddresses - 1; ++i) {
        for (int j = 0; j < numAddresses - i - 1; ++j) {
            if (addresses[j].city > addresses[j + 1].city) {
                // Меняем адреса местами
                Address temp = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = temp;
            }
        }
    }

    // Открываем файл для записи
    std::ofstream outputFile("out.txt");
    if (!outputFile.is_open()) {
        std::cerr << "Не удалось открыть файл" << std::endl;
        delete[] addresses;
        return 1;
    }

    // Записываем количество адресов
    outputFile << numAddresses << std::endl;

    // Записываем отсортированные адреса
    for (int i = 0; i < numAddresses; ++i) {
        outputFile << addresses[i].city << ", "
            << addresses[i].street << ", "
            << addresses[i].house << ", "
            << addresses[i].apartment;

        if (i < numAddresses - 1) {
            outputFile << std::endl;
        }
    }

    outputFile.close();
    return 0;
}