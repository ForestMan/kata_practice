// CmdLineParams.cpp 

#include "CmdLineParams.h"
#include "Utils.h"
#include <stdio.h>
#include <string>
#include <vector>
#include <filesystem>
#include <system_error>
#include <strsafe.h>
#include <sstream>

//-----------------------------------------------------------------------------------------------------------
namespace CmdLineUtil
{
	int Parameter::sm_NextParameterIndex = 0;

	//-----------------------------------------------------------------------------------------------------------
	Arguments::Arguments(const Parameter* params, size_t paramCount)
	{
		for (size_t paramIndex = 0; paramIndex < paramCount; ++paramIndex)
		{
			m_Parameters.insert(std::make_pair(params[paramIndex].Id, params + paramIndex));
		}
	}
	//-----------------------------------------------------------------------------------------------------------

	bool Arguments::ParseCommandLine(int argc, const wchar_t** argv)
	{
		m_ExeName = Path(argv[0]).stem();
		m_CommandLine = argv[0];

		std::unordered_map<std::wstring, int> parameterNameLookup;
		for (const auto& kvp : m_Parameters)
		{
			if (kvp.second->m_ShortName)
			{
				std::wstring shortName(kvp.second->m_ShortName);
				std::transform(shortName.begin(), shortName.end(), shortName.begin(), ::towlower);
				parameterNameLookup.insert(std::make_pair(shortName, kvp.second->Id));
			}

			std::wstring longName(kvp.second->m_LongName);
			std::transform(longName.begin(), longName.end(), longName.begin(), ::towlower);
			parameterNameLookup.insert(std::make_pair(longName, kvp.second->Id));
		}

		for (int i = 1; i < argc; )
		{
			m_CommandLine += ' ';
			m_CommandLine += argv[i];

			std::wstring arg = (argv[i][0] == '-' || argv[i][0] == '/') ? argv[i] + 1 : argv[i];
			std::transform(arg.begin(), arg.end(), arg.begin(), ::towlower);

			auto foundIt = parameterNameLookup.find(arg);
			if (foundIt == parameterNameLookup.end())
			{
				LogError("Unknown parameter: \"%ls\"\n", argv[i]);
				return false;
			}

			int paramIndex = foundIt->second;
			const Parameter& param = *m_Parameters[paramIndex];
			int iNextArg = i + 1;

			StringValues values;

			while (iNextArg < argc && argv[iNextArg][0] != '-')
			{
				m_CommandLine += ' ';
				m_CommandLine += argv[iNextArg];

				values.push_back(argv[iNextArg]);
				++iNextArg;
			}

			if (values.size() < (size_t)param.m_MinNumValues)
			{
				LogError("%ls %ls - Missing arguments\n\n", m_ExeName.c_str(), argv[i]);
				LogInfo("Usage:\n");
				PrintUsage(param);
				return false;
			}
			if (values.size() > (size_t)param.m_MaxNumValues)
			{
				LogError("%ls %ls - Too many arguments\n\n", m_ExeName.c_str(), argv[i]);
				LogInfo("Usage:\n");
				PrintUsage(param);
				return false;
			}

			m_Arguments.emplace(std::make_pair(paramIndex, std::move(values)));

			i = iNextArg;
		}
		return true;
	}
	//-----------------------------------------------------------------------------------------------------------

	bool Arguments::HasArgument(const Parameter& param) const
	{
		return (m_Arguments.find(param.Id) != m_Arguments.end());
	}
	//-----------------------------------------------------------------------------------------------------------

	size_t Arguments::GetArgumentCount(const Parameter& param) const
	{
		auto foundIt = m_Arguments.find(param.Id);
		if (foundIt != m_Arguments.end())
		{
			return foundIt->second.size();
		}
		return 0;
	}
	//-----------------------------------------------------------------------------------------------------------

	std::wstring Arguments::GetArgument(const Parameter& param, size_t index /*= 0*/) const
	{
		auto foundIt = m_Arguments.find(param.Id);

		if (foundIt != m_Arguments.end())
		{
			if (foundIt->second.size() > index)
			{
				return foundIt->second[index];
			}
		}
		return {};
	}
	//-----------------------------------------------------------------------------------------------------------

	void Arguments::PrintHelp() const
	{
		LogInfo("SymbolCheck.exe - Utility to compare and check symbols in localization files.\n");
		LogInfo("Usage:\n");

		for (int i = 0; i < (int)m_Parameters.size(); ++i)
		{
			const Parameter* const param = m_Parameters.find(i)->second;
			if (param->m_ShortName[0] != '\0')
			{
				LogInfo("  %ls (short %ls)\n", param->m_LongName, param->m_ShortName);
			}
			else
			{
				LogInfo("  %ls\n", param->m_LongName);
			}

			PrintUsage(*param);
		}
	}
	//-----------------------------------------------------------------------------------------------------------

	void Arguments::PrintUsage(const Parameter& param) const
	{
		LogInfo("    %ls ", m_ExeName.c_str());
		LogInfo(param.m_Usage, param.m_LongName);
		LogInfo("\n");

		std::stringstream ss(param.m_Help);
		std::string line;

		while (std::getline(ss, line, '\n'))
		{
			LogInfo("\t%s\n", line.c_str());
		}
		LogInfo("\n");
	}
	//-----------------------------------------------------------------------------------------------------------
}

//-----------------------------------------------------------------------------------------------------------
