// SymbolCheck.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <filesystem>
#include <Windows.h>

/// <summary>
/// 
/// </summary>
/// 
/// 
#include <sstream>
#include <locale>
#include <codecvt>
#include <io.h>
#include <fcntl.h>

#define TEXT_FILE_PATH      "D:\\test.txt"
#define ENCODING_ASCII      0
#define ENCODING_UTF8       1
#define ENCODING_UTF16LE    2
#define ENCODING_UTF16BE    3

std::string readFile(std::string path)
{
	std::string result;
	std::ifstream ifs(path.c_str(), std::ios::binary);
	std::stringstream ss;
	int encoding = ENCODING_ASCII;

	if (!ifs.is_open()) {
		// Unable to read file
		result.clear();
		return result;
	}
	else if (ifs.eof()) {
		result.clear();
	}
	else {
		int ch1 = ifs.get();
		int ch2 = ifs.get();
		if (ch1 == 0xff && ch2 == 0xfe) {
			// The file contains UTF-16LE BOM
			encoding = ENCODING_UTF16LE;
		}
		else if (ch1 == 0xfe && ch2 == 0xff) {
			// The file contains UTF-16BE BOM
			encoding = ENCODING_UTF16BE;
		}
		else {
			int ch3 = ifs.get();
			if (ch1 == 0xef && ch2 == 0xbb && ch3 == 0xbf) {
				// The file contains UTF-8 BOM
				encoding = ENCODING_UTF8;
			}
			else {
				// The file does not have BOM
				encoding = ENCODING_ASCII;
				ifs.seekg(0);
			}
		}
	}
	//ss << ifs.rdbuf() << ' ';
	//if (encoding == ENCODING_UTF16LE) {
	//	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> utfconv;
	//	result = utfconv.to_bytes(std::wstring((wchar_t*)ss.str().c_str()));
	//}
	//else if (encoding == ENCODING_UTF16BE) {
	//	std::string src = ss.str();
	//	std::string dst = src;
	//	// Using Windows API
	//	_swab(&src[0u], &dst[0u], src.size() + 1);
	//	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> utfconv;
	//	result = utfconv.to_bytes(std::wstring((wchar_t*)dst.c_str()));
	//}
	//else if (encoding == ENCODING_UTF8) {
	//	result = ss.str();
	//}
	//else {
	//	result = ss.str();
	//}
	return result;
}

/// <summary>
/// 
/// </summary>

using namespace std;
namespace fs = std::filesystem;

std::string ConvertWideToUtf8(const std::wstring& wstr)
{
	int count = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), wstr.length(), NULL, 0, NULL, NULL);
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


std::wstring ReadTextFile(fs::path path)
{
	std::wifstream file(path, std::ios::binary);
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

	std::stringstream ss;
	ss << file.rdbuf();
	wstring result = std::wstring((wchar_t*)ss.str().c_str());
	std::wcout << result << "\n";

	//std::wstring buffer(size, '\0');
	//if (file.read(&buffer[0], size)) 
	//{
	//	std::cout << "File loaded into memory. Size: " << size << " bytes." << std::endl;
	//	//result = ConvertWideToUtf8(buffer);
	//	std::wcout << buffer << "\n";
	//	//result = ConvertWideToUtf8(buffer);
	//	//std::wcout << result << "\n";
	//}
	//else 
	//{
	//	std::cerr << "Failed to read the file." << std::endl;
	//	buffer = L"Error: Failed to read the file.";
	//}

	file.close();
	return result;
}

std::wstring ReadTextFile2(fs::path path)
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
		std::cout << "File loaded into memory. Size: " << size << " bytes." << std::endl;
		//result = ConvertWideToUtf8(buffer);
		std::wcout << (wchar_t*)buffer << "\n";
		//result = ConvertWideToUtf8(buffer);
		//std::wcout << result << "\n";
	}
	else 
	{
		std::cerr << "Failed to read the file." << std::endl;
		//buffer = L"Error: Failed to read the file.";
	}

	wstring result = (wchar_t*)buffer;
	file.close();
	return result;
}

int main(int argc, char* argv[])
{
	for (int count = 0; count < argc; count++)
	{
		std::cout << argv[count] << "\n";
	}

	fs::path wildcardFilePath = argv[2];
	if (!fs::exists(wildcardFilePath)) {
		std::cerr << "File does not exist." << std::endl;
		return 1;
	}

	fs::path locFilePath = argv[4];
	if (!fs::exists(locFilePath)) {
		std::cerr << "File does not exist." << std::endl;
		return 1;
	}

	wstring wilcard = ReadTextFile2(wildcardFilePath);
	wstring loc = ReadTextFile2(locFilePath);

	for(int i=0; i<loc.length();i++)
	{
		if (wilcard.find(loc[i]) == string::npos)
		{
			wchar_t glyph = loc[i];
			if (glyph != '\n' && glyph != '\r')
			{
				std::wcout << L"Missing glyph - " << loc[i] << "\n";
			}
		}
	}

	std::cout << "Hello World!\n";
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
