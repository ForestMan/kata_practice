#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
	TEST_CLASS(CppKataTest_RepeatedStrings)
	{
	public:

		TEST_METHOD(CppKataTest_RepeatedStrings_EmptyString)
		{
			std::string str{ "" };
			long long repeatNumber = 10;
			long long expectedResult = 0;

			long long result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_NoRepeats)
		{
			std::string str{ "aaa" };
			long long repeatNumber = 0;
			long long expectedResult = 0;

			long long result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_NoASymbol)
		{
			std::string str{ "cd" };
			long long repeatNumber = 10;
			long long expectedResult = 0;

			long long result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_SimpleString)
		{
			std::string str{ "aba" };
			long long repeatNumber = 10;
			long long expectedResult = 7;

			long long result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_LongString)
		{
			std::string str{ "a" };
			long long repeatNumber = 1000000000000;
			long long expectedResult = 1000000000000;

			long long result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}
	};
}