#include <iostream>
#include <string>

int main() {
    std::string name, studentID, className;

    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    std::cout << "Enter Student ID: ";
    std::cin >> studentID;
    std::cout << "Enter Class: ";
    std::cin >> className;

    std::cout << "\n---- Student Information ----" << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "ID: " << studentID << std::endl;
    std::cout << "Class: " << className << std::endl;

    return 0;
}
