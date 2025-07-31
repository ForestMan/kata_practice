// Utils.h

#pragma once

#include <filesystem>
#include <windows.h>
#include <unordered_map>

//-----------------------------------------------------------------------------------------------------------

using Path = std::filesystem::path;

//-----------------------------------------------------------------------------------------------------------

enum LogType
{
	Info = 0,
	Warn,
	Error,
	Verbose,
	Count,
};

struct FileInfo
{
	Path path;
	FILETIME lastWriteTime;
}; 

extern bool SetLogPath(const Path& path);
extern void EnableVerboseLogging(bool verbose);
extern bool IsVerboseLogging();
//extern void LogInfo(const char* msg);
extern void LogInfo(_Printf_format_string_ const char* fmt, ...);
extern void LogWarn(_Printf_format_string_ const char* fmt, ...);
extern void LogError(_Printf_format_string_ const char* fmt, ...);
extern void LogVerbose(_Printf_format_string_ const char* fmt, ...);
extern void Log(LogType type, _Printf_format_string_ const char* fmt, ...);
extern void FlushLog();

extern bool CreateDirectoryTree(const Path& dirPath);
extern bool DoesFileExist(const Path& path);
extern bool DoesDirectoryExist(const Path& path);

//-----------------------------------------------------------------------------------------------------------

