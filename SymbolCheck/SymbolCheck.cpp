// SymbolCheck.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <filesystem>
#include <Windows.h>
#include <map>
#include <locale>
#include <locale.h>
#include <stdlib.h>

#  include <io.h>
#  include <fcntl.h>

#define ENCODING_ASCII      0
#define ENCODING_UTF8       1
#define ENCODING_UTF16LE    2
#define ENCODING_UTF16BE    3

using namespace std;
namespace fs = std::filesystem;

std::string ConvertWideToUtf8(const std::wstring& wstr)
{
	size_t count = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), wstr.length(), NULL, 0, NULL, NULL);
	std::string str(count, 0);
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &str[0], count, NULL, NULL);
	return str;
}

std::wstring ConvertUtf8ToWide(const std::string& str)
{
	int count = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), str.length(), NULL, 0);
	std::wstring wstr(count, 0);
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), str.length(), &wstr[0], count);
	return wstr;
}

std::wstring ReadTextFile(fs::path path, bool printOutFile = false)
{
	std::ifstream file(path, std::ios::binary | std::ios::ate);
	if (!file) {
		std::cerr << "Failed to open the file." << std::endl;
		return wstring(L"Error: Failed to open the file.");
	}

	std::streamsize size = file.tellg();
	file.seekg(0, std::ios::beg);

	int encoding = ENCODING_ASCII;
	int ch1 = file.get();
	int ch2 = file.get();
	if (ch1 == 0xff && ch2 == 0xfe) {
		// The file contains UTF-16LE BOM
		encoding = ENCODING_UTF16LE;
	}
	else if (ch1 == 0xfe && ch2 == 0xff) {
		// The file contains UTF-16BE BOM
		encoding = ENCODING_UTF16BE;
	}
	else {
		int ch3 = file.get();
		if (ch1 == 0xef && ch2 == 0xbb && ch3 == 0xbf) {
			// The file contains UTF-8 BOM
			encoding = ENCODING_UTF8;
		}
		else {
			// The file does not have BOM
			encoding = ENCODING_ASCII;
			file.seekg(0);
		}
	}

	char* buffer = new char[size-2];
	if (file.read(&buffer[0], size-2)) 
	{
		std::wcout << "File loaded into memory. Size: " << size << " bytes." << std::endl;
		if (printOutFile)
		{
			std::wcout << (wchar_t*)buffer;
			std::wcout << L"\n";	
		}
	}
	else 
	{
		std::cerr << "Failed to read the file." << std::endl;
	}

	wstring result = (wchar_t*)buffer;
	file.close();
	return result;
}

void Split(wstring inText, vector<wstring>& outLines)
{
	wstring curLine;

	curLine.clear();
	for (int curPos=0;curPos<inText.length();curPos++)
	{
		curLine.push_back(inText[curPos]);
		//curLine.append(&inText[curPos]);
		if (inText[curPos] == '\n')
		{
			outLines.push_back(curLine);
			curLine.clear();
		}
	}
}


std::map<string, string> CmdArgument;
std::vector<wstring> LocLines;

bool ParseCmdArguments(int argc, char* argv[])
{
	int result{0};
	for (int argCount = 1; argCount < argc; argCount++)
	{
		string argument(argv[argCount]);
		if (argument == "-wildcard")
		{
			CmdArgument.insert(std::pair<string, string>(argument, argv[argCount + 1]));

			result++;
			argCount++;
		}
		else if (argument == "-textfile")
		{
			CmdArgument.insert(std::pair<string, string>(argument, argv[argCount + 1]));

			result++;
			argCount++;
		}
		else if (argument == "-output")
		{
			CmdArgument.insert(std::pair<string, string>(argument, argv[argCount + 1]));

			result++;
			argCount++;
		}
		else
		{
			std::cout << "Not expected argument: " << argv[argCount] << "\n";
		}
	}

	return result >= 2;
}

int main(int argc, char* argv[])
{
	/*std::locale::global(std::locale(""));
	std::wcout.imbue(std::locale());*/

	constexpr char cp_utf16le[] = ".1200";
	setlocale(LC_ALL, cp_utf16le);
	_setmode(_fileno(stdout), _O_WTEXT);

	if (!ParseCmdArguments(argc, argv))
	{
		std::cerr << "Parameters ." << std::endl;
		return 1;
	}

	fs::path wildcardFilePath = CmdArgument["-wildcard"];
	if (!fs::exists(wildcardFilePath)) 
	{
		std::cerr << "Wildcard file does not exist." << std::endl;
		return 1;
	}

	fs::path locFilePath = CmdArgument["-textfile"];
	if (!fs::exists(locFilePath)) 
	{
		std::cerr << "Text file does not exist." << std::endl;
		return 1;
	}

	wstring wilcard = ReadTextFile(wildcardFilePath);
	wstring loc = ReadTextFile(locFilePath);

	LocLines.clear();
	Split(loc, LocLines);

	int failCount{ 0 };
	for (int curLine = 0; curLine < LocLines.size(); curLine++)
	{
		for (int i = 0; i < LocLines[curLine].length(); i++)
		{
			if (wilcard.find(LocLines[curLine][i]) == string::npos)
			{
				wchar_t glyph = LocLines[curLine][i];
				if (glyph != '\n' && glyph != '\r')
				{
					failCount++;
					std::wcout << "Missing glyph - " << LocLines[curLine][i] << "\n";
					std::wcout << "Loc line:" << LocLines[curLine] << "\n";
				}
			}
		}
	}

	std::wcout << "Hello World!\n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
