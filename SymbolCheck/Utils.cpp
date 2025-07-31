// Utils.cpp 

#include "Utils.h"
#include <stdio.h>
#include <string>
#include <vector>
#include <filesystem>
#include <system_error>
#include <strsafe.h>
#include <windows.h>
#include <sstream>

//-----------------------------------------------------------------------------------------------------------
class Logger
{
public:
	Logger() = default;
	~Logger()
	{
		if (m_FileHandle != INVALID_HANDLE_VALUE)
		{
			CloseHandle(m_FileHandle);
		}
	}

	void Add(LogType type, const char* message)
	{
		std::string msg(message);

		if (m_FileHandle == INVALID_HANDLE_VALUE)
		{
			m_PendingMessages.push_back(std::make_pair(type, msg));
		}
		else
		{
			WriteMessage(type, msg);
		}
	}

	bool OpenLog(const Path& path)
	{
		m_FileHandle = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

		if (m_FileHandle == INVALID_HANDLE_VALUE)
		{
			LogError("Failed to create log file: \"%s\"\n", path.c_str());
			return false;
		}
		else
		{
			FlushLog();
			return true;
		}
	}

	void CloseLog()
	{
		if (m_FileHandle != INVALID_HANDLE_VALUE)
		{
			FlushLog();
			CloseHandle(m_FileHandle);
			m_FileHandle = INVALID_HANDLE_VALUE;
		}
	}


private:
	void WriteMessage(LogType type, const std::string& message)
	{
		DWORD bytesWritten = 0;
		WriteFile(m_FileHandle, message.data(), (DWORD)message.size(), &bytesWritten, nullptr);
	}

	void FlushLog()
	{
		for (const auto& typeMessagePair : m_PendingMessages)
		{
			WriteMessage(typeMessagePair.first, typeMessagePair.second);
		}
		m_PendingMessages.clear();
	}

private:
	HANDLE m_FileHandle = INVALID_HANDLE_VALUE;
	std::vector<std::pair<LogType, std::string>> m_PendingMessages;
};

static Logger gLog;
static bool gVerboseLogging = false;

//-----------------------------------------------------------------------------------------------------------
bool SetLogPath(const Path& path)
{
	return gLog.OpenLog(path);
}
//-----------------------------------------------------------------------------------------------------------
void EnableVerboseLogging(bool verbose)
{
	gVerboseLogging = verbose;
}
//-----------------------------------------------------------------------------------------------------------
bool IsVerboseLogging()
{
	return gVerboseLogging;
}
//-----------------------------------------------------------------------------------------------------------

static void MyPrint(LogType type, const char* msg)
{
	std::string outString;
	
	switch (type)
	{
	case LogType::Warn:		outString = "Warning: ";	break;
	case LogType::Error:	outString = "Error: ";		break;
	default: break;
	}

	outString += msg;

	if (type == LogType::Error)
	{
		fprintf(stderr, outString.c_str());
	}
	else
	{
		printf(outString.c_str());
	}
//	fflush((type == Log::MessageType::Error) ? stderr : stdout);
	gLog.Add(type, outString.c_str());
}
//-----------------------------------------------------------------------------------------------------------
static void MyPrintF(LogType type, const char* format, va_list& args)
{
	constexpr size_t kMaxMessageLen = 4095;
	char buffer[kMaxMessageLen + 1];

	if (vsprintf_s(buffer, kMaxMessageLen, format, args) < 0)
	{
		fprintf(stderr, "ERROR: Failed to format message\n");
		//		fflush(stderr);
		gLog.Add(LogType::Error, "ERROR: Failed to format message");
	}
	else
	{
		MyPrint(type, buffer);
	}
}
//-----------------------------------------------------------------------------------------------------------
//void LogInfo(const char* msg)
//{
//	MyPrint(LogType::Info, msg);
//}
void LogInfo(_Printf_format_string_ const char* format, ...)
{
	va_list args;
	va_start(args, format);
	MyPrintF(LogType::Info, format, args);
	va_end(args);
}
void LogWarn(_Printf_format_string_ const char* format, ...)
{
	va_list args;
	va_start(args, format);
	MyPrintF(LogType::Warn, format, args);
	va_end(args);
}
void LogError(_Printf_format_string_ const char* format, ...)
{
	va_list args;
	va_start(args, format);
	MyPrintF(LogType::Error, format, args);
	va_end(args);
}
void LogVerbose(_Printf_format_string_ const char* format, ...)
{
	if (gVerboseLogging)
	{
		va_list args;
		va_start(args, format);
		MyPrintF(LogType::Verbose, format, args);
		va_end(args);
	}
}
//-----------------------------------------------------------------------------------------------------------
void Log(LogType type, _Printf_format_string_ const char* format, ...)
{
	if (type != LogType::Verbose || gVerboseLogging)
	{
		va_list args;
		va_start(args, format);
		MyPrintF(type, format, args);
		va_end(args);
	}
}
//------------------------------------------------------------
void FlushLog()
{

}

bool CreateDirectoryTree(const Path& dirPath)
{
	Path created(dirPath);
	std::vector<std::wstring> remaining;

	while (!created.empty())
	{
		if (CreateDirectoryW(created.c_str(), nullptr))
		{
			LogInfo("Created directory \"%ls\"\n", created.c_str());
			break;
		}
		DWORD errValue = GetLastError();
		if (errValue == ERROR_ALREADY_EXISTS)
		{
			break;
		}
		else if (errValue == ERROR_PATH_NOT_FOUND)
		{
			remaining.push_back(created.filename());
			created = created.parent_path();
		}
	}

	while (!remaining.empty())
	{
		created.append(remaining.back());
		remaining.pop_back();

		if (!CreateDirectoryW(created.c_str(),nullptr))
		{
			DWORD errValue = GetLastError();
			if (errValue != ERROR_ALREADY_EXISTS)
			{
				std::string message = std::system_category().message(errValue);
				LogError("Failed to create directory: \"%ls\" - %s (%u)", created.c_str(), message.c_str(), errValue);
				return false;
			}
		}
		else
		{
			LogInfo("Created directory \"%ls\"\n", created.c_str());
		}
	}
	return true;
}
//------------------------------------------------------------
bool DoesFileExist(const Path& path)
{
	DWORD dwAttrib = GetFileAttributesW(path.c_str());

	return (dwAttrib != INVALID_FILE_ATTRIBUTES) && !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY);
}
//------------------------------------------------------------
bool DoesDirectoryExist(const Path& path)
{
	DWORD dwAttrib = GetFileAttributesW(path.c_str());

	return (dwAttrib & FILE_ATTRIBUTE_DIRECTORY);
}
//------------------------------------------------------------

//bool RunProcessCollectOutput(const std::wstring& cmdLine, std::string &outputText)
//{
//	constexpr size_t BUFSIZE = 4096;
//
//	HANDLE g_hChildStd_OUT_Rd = NULL;
//	HANDLE g_hChildStd_OUT_Wr = NULL;
//
//	// Set the bInheritHandle flag so pipe handles are inherited. 
//	SECURITY_ATTRIBUTES saAttr;
//	saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
//	saAttr.bInheritHandle = TRUE;
//	saAttr.lpSecurityDescriptor = NULL;
//
//	// Create a pipe for the child process's STDOUT. 
//	if (!CreatePipe(&g_hChildStd_OUT_Rd, &g_hChildStd_OUT_Wr, &saAttr, 0))
//	{
//		LogError("StdoutRd CreatePipe failed");
//		return false;
//	}
//
//	// Ensure the read handle to the pipe for STDOUT is not inherited.
//	if (!SetHandleInformation(g_hChildStd_OUT_Rd, HANDLE_FLAG_INHERIT, 0))
//	{
//		LogError("Stdout SetHandleInformation failed");
//		return false;
//	}
//
//	// Create a child process that uses the previously created pipes for STDIN and STDOUT.
//	{
//		TCHAR szCmdline[] = TEXT("child");
//		PROCESS_INFORMATION piProcInfo;
//		STARTUPINFO siStartInfo;
//
//		// Set up members of the PROCESS_INFORMATION structure. 
//		ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));
//
//		// Set up members of the STARTUPINFO structure. 
//		// This structure specifies the STDIN and STDOUT handles for redirection.
//		ZeroMemory(&siStartInfo, sizeof(STARTUPINFO));
//		siStartInfo.cb = sizeof(STARTUPINFO);
//		siStartInfo.hStdError = g_hChildStd_OUT_Wr;
//		siStartInfo.hStdOutput = g_hChildStd_OUT_Wr;
//		siStartInfo.dwFlags |= STARTF_USESTDHANDLES;
//
//		// Create the child process. 
//		BOOL bSuccess = CreateProcess(NULL,
//			const_cast<wchar_t*>(cmdLine.c_str()),	// command line 
//			NULL,				// process security attributes 
//			NULL,				// primary thread security attributes 
//			TRUE,				// handles are inherited 
//			0,					// creation flags 
//			NULL,				// use parent's environment 
//			NULL,				// use parent's current directory 
//			&siStartInfo,		// STARTUPINFO pointer 
//			&piProcInfo);		// receives PROCESS_INFORMATION 
//
//		// If an error occurs, exit the application. 
//		if (!bSuccess)
//		{
//			LogError("CreateProcess failed");
//			return false;
//		}
//		// Close handles to the child process and its primary thread.
//		// Some applications might keep these handles to monitor the status
//		// of the child process, for example. 
//		CloseHandle(piProcInfo.hProcess);
//		CloseHandle(piProcInfo.hThread);
//
//		// Close handles to the stdout pipes no longer needed by the child process.
//		// If they are not explicitly closed, there is no way to recognize that the child process has ended.
//		CloseHandle(g_hChildStd_OUT_Wr);
//	}
//
//	// Read output from the child process's pipe for STDOUT
//	// and write to the parent process's pipe for STDOUT. 
//	// Stop when there is no more data. 
//	{
//		DWORD dwRead;
//		CHAR chBuf[BUFSIZE];
//		BOOL bSuccess = FALSE;
//		HANDLE hParentStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
//
//		for (;;)
//		{
//			bSuccess = ReadFile(g_hChildStd_OUT_Rd, chBuf, BUFSIZE, &dwRead, NULL);
//			if (!bSuccess || dwRead == 0)
//			{
//				break;
//			}
//			
//			size_t oldSize = outputText.size();
//			outputText.resize(oldSize + dwRead);
//			memcpy(outputText.data() + oldSize, chBuf, dwRead);
//		}
//	}
//
//	// The remaining open handles are cleaned up when this process terminates. 
//	// To avoid resource leaks in a larger application, close handles explicitly. 
//	CloseHandle(g_hChildStd_OUT_Rd);
//	return true;
//}
//------------------------------------------------------------

//bool GetFileTimesFromPerforce(const Path& path, std::unordered_map<std::wstring, FILETIME>& lastPerforceMapWriteTimes)
//{
//	std::wstring cmdLine(TEXT("p4.exe filelog -t "));
//	cmdLine += path.c_str();
//	cmdLine += TEXT("\\...\\*.ushaderprecache");
//
//	std::string outputText;
//	if (!RunProcessCollectOutput(cmdLine, outputText))
//	{
//		return false;
//	}
//
//	// Parse output for most recent file time
//	std::stringstream ss(outputText);
//	std::wstring currentMapAndFilename;
//
//	for (std::string line; std::getline(ss, line, '\n');)
//	{
//		if (currentMapAndFilename.empty())
//		{
//			// Find new file path line, checking for starting with //
//			if (!line._Starts_with("//"))
//			{
//				continue;
//			}
//			if (line.back() == '\r')
//			{
//				line.pop_back();
//			}
//
//			// trim revision number
//			size_t index = line.rfind('#');
//			if (index != std::string::npos)
//			{
//				line = line.substr(0, index);
//			}
//			std::replace(line.begin(), line.end(), '/', '\\'); // replace all '/' with '\\'
//
//			currentMapAndFilename = CreateMapAndFilenameFromPath(line);
//			std::transform(currentMapAndFilename.begin(), currentMapAndFilename.end(), currentMapAndFilename.begin(), ::towlower);
//		}
//		else
//		{
//			// ... #10 change 2842950 edit on 2024/10/16 04:05:52 by ext_sumo\petee@ext_sumo\petee_SHF-14788-D_7783_pender (binary) '{Sumo] Update PSODescs. Removed'
//			SYSTEMTIME sysTime = {};
//			uint32_t version, changeList;
//			constexpr unsigned int stringLen = 256;
//			char operation[stringLen];
//
//			if (sscanf_s(line.c_str(), "... #%u change %u %s on %hu/%hu/%hu %hu:%hu:%hu", &version, &changeList, operation, stringLen, &sysTime.wYear, &sysTime.wMonth, &sysTime.wDay, &sysTime.wHour, &sysTime.wMinute, &sysTime.wSecond) == 9)
//			{
//				if (strcmp(operation, "edit") == 0)
//				{
//					// Found most recent edit
//					FILETIME fileTime;
//					if (SystemTimeToFileTime(&sysTime, &fileTime))
//					{
//						lastPerforceMapWriteTimes.insert(std::make_pair(currentMapAndFilename, fileTime));
//						currentMapAndFilename.clear();
//					}
//				}
//			}
//		}
//	}
//	return true;
//}
//------------------------------------------------------------
