#include <iostream>
#include <fstream>

struct employee 
{
    int num;
    char name[10];
    double hours;
};

int main(int argc, char* argv[])
{
    const char* file = argv[1];
    int count = std::atoi(argv[2]);
    std::ofstream fout(file, std::ios::binary);
    for (size_t i = 0; i < count; ++i)
    {
        employee a;
        std::cout << "Enter number: ";
        std::cin >> a.num;
        std::cout << "Enter name: ";
        std::cin >> a.name;
        std::cout << "Enter hours: ";
        std::cin >> a.hours;
        fout.write((char*)&a, sizeof(a));
    }
    fout.close();
    std::cout << "All information were written\n";
    return 0;
}