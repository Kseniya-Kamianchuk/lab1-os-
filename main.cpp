#include <windows.h>
#include <iostream>
#include <conio.h>
#include <string>
#include <fstream>

struct employee
{
	int num;
	char name[10];
	double hours;
};


int main()
{
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	std::string binFileName;
	int count;
	std::cout << "Enter binary file name: ";
	std::cin >> binFileName;
	std::cout << "Enter records count: ";
	std::cin >> count;
	std::string cmd1Str = "Creator.exe " + binFileName + " " + std::to_string(count);
	char* cmd1 = _strdup(cmd1Str.c_str());
	if (!CreateProcess(NULL, cmd1, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
	{
		_cputs("The new process is not created.\n");
		_cputs("Check a name of the process.\n");
		_cputs("Press any key to finish.\n");
		_getch();
		return 0;
	}
	WaitForSingleObject(pi.hProcess, INFINITE);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	free(cmd1);

	std::cout << "\n    File content    \n";
	std::ifstream inFile(binFileName, std::ios::binary);
	employee e;
	while (inFile.read((char*)&e, sizeof(e))) {
		std::cout << e.num << " " << e.name << " " << e.hours << "\n";
	}
	inFile.close();
	std::cout << '\n';
	
	std::string reportFileName;
	double rate;
	std::cout << "Enter report file name: ";
	std::cin >> reportFileName;
	std::cout << "Enter rate per hour: ";
	std::cin >> rate;
	std::string cmd2Str = "Reporter.exe " + binFileName + " " + reportFileName + " " + std::to_string(rate);
	char* cmd2 = _strdup(cmd2Str.c_str());
	if (!CreateProcess(NULL, cmd2, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
	{
		_cputs("The new process is not created.\n");
		_cputs("Check a name of the process.\n");
		_cputs("Press any key to finish.\n");
		_getch();
		return 0;
	}
	WaitForSingleObject(pi.hProcess, INFINITE);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	free(cmd2);

	std::cout << "\n    Report    \n";
	std::ifstream repFile(reportFileName);
	std::string line;
	while (std::getline(repFile, line)) {
		std::cout << line << "\n";
	}
	repFile.close();
	std::cout << '\n';

	std::cin.ignore();
	std::cin.get();
	return 0;
}