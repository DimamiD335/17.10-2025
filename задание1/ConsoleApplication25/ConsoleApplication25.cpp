#include <iostream>
#include <fstream>
#include <string>

class Address {
public:
    std::string city;
    std::string street;
    std::string house;
    std::string apartment;
};

int main() {
    std::ifstream inputFile("in.txt");
    if (!inputFile.is_open()) {
        std::cout << "Не удалось открыть файл in.txt" << std::endl;
        return 1;
    }


    int numAddresses;
    inputFile >> numAddresses;


    inputFile.ignore();


    Address* addresses = new Address[numAddresses];

    for (int i = 0; i < numAddresses; ++i) {
        std::getline(inputFile, addresses[i].city);
        std::getline(inputFile, addresses[i].street);
        std::getline(inputFile, addresses[i].house);
        std::getline(inputFile, addresses[i].apartment);
    }

    inputFile.close();

    std::ofstream outputFile("out.txt");
    if (!outputFile.is_open()) {
        std::cerr << "Не удалось открыть файл out.txt" << std::endl;
        delete[] addresses;
        return 1;
    }


    outputFile << numAddresses << std::endl;

    for (int i = numAddresses - 1; i >= 0; --i) {
        outputFile << addresses[i].city << ", "
            << addresses[i].street << ", "
            << addresses[i].house << ", "
            << addresses[i].apartment;

        if (i > 0) {
            outputFile << std::endl;
        }
    }

    outputFile.close();
}