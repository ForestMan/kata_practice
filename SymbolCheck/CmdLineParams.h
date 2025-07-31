// CmdLineParams.h

#pragma once

#include <string>
#include <unordered_map>

//-----------------------------------------------------------------------------------------------------------

namespace CmdLineUtil
{
	class Parameter 
	{
	public:
		Parameter(const wchar_t* longName, const wchar_t* shortName, int numValues, const char* usage, const char* help)
			: Id(sm_NextParameterIndex++)
			, m_LongName(longName)
			, m_ShortName(shortName)
			, m_MinNumValues(numValues)
			, m_MaxNumValues(numValues)
			, m_Usage(usage)
			, m_Help(help)
		{}

		Parameter(const wchar_t* longName, int minNumValues, int maxNumValues, const char* usage, const char* help)
			: Id(sm_NextParameterIndex++)
			, m_LongName(longName)
			, m_ShortName(nullptr)
			, m_MinNumValues(minNumValues)
			, m_MaxNumValues(maxNumValues)
			, m_Usage(usage)
			, m_Help(help)
		{}

	public:
		int Id;
		const wchar_t* m_LongName;
		const wchar_t* m_ShortName;
		int m_MinNumValues;
		int m_MaxNumValues;
		const char* m_Usage;
		const char* m_Help;
		

	private:
		static int sm_NextParameterIndex;
	};

	class Arguments
	{
	public:
		using StringValues = std::vector<std::wstring>;

	public:
		Arguments(const Parameter* params, size_t paramCount);
		template<int count> Arguments(const Parameter(&params)[count]) : Arguments(params, count) {}

		bool ParseCommandLine(int argc, const wchar_t** argv);

		const std::wstring& GetCommandLine() const
		{
			return m_CommandLine;
		}

		bool HasArgument(const Parameter& param) const;

		size_t GetArgumentCount(const Parameter& param) const;

		std::wstring GetArgument(const Parameter& param, size_t index = 0) const;

		void PrintHelp() const;
		void PrintUsage(const Parameter& param) const;

	private:
		std::unordered_map<int, const Parameter*> m_Parameters;
		std::unordered_map<int, StringValues> m_Arguments;
		std::wstring m_ExeName;
		std::wstring m_CommandLine;
	};
};

//-----------------------------------------------------------------------------------------------------------
