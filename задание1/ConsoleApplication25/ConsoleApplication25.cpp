#include <iostream>
#include <fstream>
#include <string>

class Address {
private:
    std::string city;
    std::string street;
    std::string house;
    std::string apartment;

public:
  
    Address(std::string c, std::string s, std::string h, std::string a)
        : city(c), street(s), house(h), apartment(a) {
    }

   
    std::string getCity() const { return city; }
    std::string getStreet() const { return street; }
    std::string getHouse() const { return house; }
    std::string getApartment() const { return apartment; }
};

int main() {
    setlocale(LC_ALL, "Russian");
    std::ifstream inputFile("in.txt");
    if (!inputFile.is_open()) {
        std::cout << "Не удалось открыть файл in.txt" << std::endl;
        return 1;
    }

    int numAddresses;
    inputFile >> numAddresses;
    inputFile.ignore();

    
    Address** addresses = new Address * [numAddresses];

    
    for (int i = 0; i < numAddresses; ++i) {
        std::string city, street, house, apartment;

        std::getline(inputFile, city);
        std::getline(inputFile, street);
        std::getline(inputFile, house);
        std::getline(inputFile, apartment);

        
        addresses[i] = new Address(city, street, house, apartment);
    }

    inputFile.close();

    std::ofstream outputFile("out.txt");
    if (!outputFile.is_open()) {
        std::cerr << "Не удалось открыть файл out.txt" << std::endl;

       
        for (int i = 0; i < numAddresses; ++i) {
            delete addresses[i];
        }
        delete[] addresses;

        return 1;
    }

    outputFile << numAddresses << std::endl;

   
    for (int i = numAddresses - 1; i >= 0; --i) {
        outputFile << addresses[i]->getCity() << ", "
            << addresses[i]->getStreet() << ", "
            << addresses[i]->getHouse() << ", "
            << addresses[i]->getApartment();

        if (i > 0) {
            outputFile << std::endl;
        }
    }

    outputFile.close();

    
    for (int i = 0; i < numAddresses; ++i) {
        delete addresses[i];
    }
    delete[] addresses;

    return 0;