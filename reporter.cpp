#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdlib>

struct employee
{
    int num;
    char name[10];
    double hours;
};

int main(int argc, char* argv[])
{
    const char* file = argv[1];
    const char* report = argv[2];
    double rate = std::atof(argv[3]);
    std::ifstream fin(file, std::ios::binary);
    std::vector<employee> list;
    employee a;
    while (fin.read((char*)&a, sizeof(a)))
    {
        list.push_back(a);
    }
    fin.close();
    std::sort(list.begin(), list.end(), [](const employee& a, const employee& b)
        {
            return a.num < b.num;
        });
    std::ofstream fout(report);
    fout << "Report of the file: " << file << '\n';
    fout << "Number\tName\tHours\tSalary\n";
    for (size_t i = 0; i < list.size(); ++i)
    {
        fout << list[i].num << '\t' << list[i].name << '\t' << list[i].hours << '\t' << rate*list[i].hours << '\n';
    }
    fout.close();
    std::cout << "All information were written in the report\n";
    return 0;
}