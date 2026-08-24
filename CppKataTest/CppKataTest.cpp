#include "pch.h"
#include "CppUnitTest.h"

#include <vector>

#include "CppKataPractice.h"

// Test framework API
// https://github.com/MicrosoftDocs/visualstudio-docs/blob/master/docs/test/microsoft-visualstudio-testtools-cppunittestframework-api-reference.md

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
	BEGIN_TEST_MODULE_ATTRIBUTE()
		TEST_MODULE_ATTRIBUTE(L"Date", L"2019/11/06")
	END_TEST_MODULE_ATTRIBUTE()

	TEST_MODULE_INITIALIZE(ModuleInitialize)
	{
		Logger::WriteMessage("In Module Initialize");
	}

	TEST_MODULE_CLEANUP(ModuleCleanup)
	{
		Logger::WriteMessage("In Module Cleanup");
	}

	TEST_CLASS(CppKataTest_KarateChop)
	{
	public:

		/*CppKataTest_KarateChop()
		{
			Logger::WriteMessage("In CppKataTest_KarateChop");
		}

		~CppKataTest_KarateChop()
		{
			Logger::WriteMessage("In ~CppKataTest_KarateChop");
		}

		TEST_CLASS_INITIALIZE(CppKataTest_KarateChop_ClassInitialize)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Class Initialize");
		}

		TEST_CLASS_CLEANUP(CppKataTest_KarateChop_ClassCleanup)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Class Cleanup");
		}

		TEST_METHOD_INITIALIZE(CppKataTest_KarateChop_MethodInitialize)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Method Initialize");
		}

		TEST_METHOD_CLEANUP(CppKataTest_KarateChop_MethodCleanup)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Method Cleanup");
		}*/

		TEST_METHOD(KarateChop_SearchAnEmptyArray)
		{
			int NumberToSearch = 10;
			int ArrayToSearch[10];

			int result = kata_practice::ChopAndFindNumber(NumberToSearch, ArrayToSearch, 0);
			Assert::AreEqual(-1, result);
		}

		TEST_METHOD(KarateChop_UnsuccessSearchOneElementArray)
		{
			int NumberToSearch = 10;
			int ArrayToSearch[10] = {1};

			int result = kata_practice::ChopAndFindNumber(NumberToSearch, ArrayToSearch, 1);
			Assert::AreEqual(-1, result);
		}

		TEST_METHOD(KarateChop_SuccessSearchOneElementArray)
		{
			int NumberToSearch = 2;
			int ArrayToSearch[10] = { 2 };

			int result = kata_practice::ChopAndFindNumber(NumberToSearch, ArrayToSearch, 1);
			Assert::AreEqual(0, result);
		}

		TEST_METHOD(KarateChop_UnsuccessSearchOddLengthArray)
		{
			int NumberToSearch = 5;
			int ArrayToSearch[10] = { 2, 6, 8 };

			int result = kata_practice::ChopAndFindNumber(NumberToSearch, ArrayToSearch, 3);
			Assert::AreEqual(-1, result);
		}

		TEST_METHOD(KarateChop_SuccessSearchOddLengthArray)
		{
			constexpr int ArrayLength = 7;
			int ArrayToSearch[ArrayLength] = { -50, -34, 0, 2, 6, 8, 10032 };

			for (int i = 0; i < ArrayLength; i++)
			{
				int result = kata_practice::ChopAndFindNumber(ArrayToSearch[i], ArrayToSearch, ArrayLength);
				Assert::AreEqual(i, result);
			}
		}

		TEST_METHOD(KarateChop_UnsuccessSearchEvenLengthArray)
		{
			int NumberToSearch = 5;
			constexpr int ArrayLength = 4;
			int ArrayToSearch[ArrayLength] = { 2, 6, 8, 24 };

			int result = kata_practice::ChopAndFindNumber(NumberToSearch, ArrayToSearch, ArrayLength);
			Assert::AreEqual(-1, result);
		}

		TEST_METHOD(KarateChop_SuccessSearchEvenLengthArray)
		{
			constexpr int ArrayLength = 6;
			int ArrayToSearch[ArrayLength] = { -34, 0, 2, 6, 8, 10032 };

			for (int i = 0; i < ArrayLength; i++)
			{
				int result = kata_practice::ChopAndFindNumber(ArrayToSearch[i], ArrayToSearch, ArrayLength);
				Assert::AreEqual(i, result);
			}
		}
	};

	TEST_CLASS(CppKataTest_CutSticks)
	{
	public:

		TEST_METHOD(KarateChop_NoStickCase)
		{
			std::vector<int> sticks{};
			std::vector<int> expectedResult{};

			std::vector<int> result = kata_practice::CutTheSticks(sticks);
			Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		}

		TEST_METHOD(KarateChop_OneStickCase)
		{
			std::vector<int> sticks{ 2 };
			std::vector<int> expectedResult{ 1 };

			std::vector<int> result = kata_practice::CutTheSticks(sticks);
			Assert::AreEqual((int)expectedResult.size(), (int)result.size());
			Assert::AreEqual(expectedResult[0], result[0]);
		}


		TEST_METHOD(KarateChop_SimpleCase123)
		{
			std::vector<int> sticks{ 1,2,3 };
			std::vector<int> expectedResult{ 3, 2, 1 };

			std::vector<int> result = kata_practice::CutTheSticks(sticks);
			Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		}

		TEST_METHOD(KarateChop_Case2)
		{
			std::vector<int> sticks{ 5, 4, 4, 2, 2, 8 };
			std::vector<int> expectedResult{ 6, 4, 2, 1 };

			std::vector<int> result = kata_practice::CutTheSticks(sticks);
			Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		}

		TEST_METHOD(KarateChop_Case3)
		{
			std::vector<int> sticks{ 1, 2, 3, 4, 3, 3, 2, 1 };
			std::vector<int> expectedResult{ 8, 6, 4, 1 };

			std::vector<int> result = kata_practice::CutTheSticks(sticks);
			Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		}
	};

	TEST_CLASS(CppKataTest_BalancedBrackets)
	{
	public:
				
		TEST_METHOD(CppKataTest_BalancedBrackets_NoBracketsCase)
		{
			std::string inputStr = "";
			std::string expectedResult = "YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_OnePairCase)
		{
			std::string inputStr = "{}";
			std::string expectedResult = "YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_SimpleCase123)
		{
			std::string inputStr = "{ [()] }";
			std::string expectedResult="YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case2)
		{
			std::string inputStr = "{[(])}";
			std::string expectedResult = "NO";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case3)
		{
			std::string inputStr = "{{[[(())]]}}";
			std::string expectedResult = "YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case4)
		{
			std::string inputStr = "}][}}(}][))]";
			std::string expectedResult = "NO";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case5)
		{
			std::string inputStr = "[](){()}";
			std::string expectedResult = "YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case6)
		{
			std::string inputStr = "({}([][]))[]()";
			std::string expectedResult = "YES";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case7)
		{
			std::string inputStr = "{)[](}]}]}))}(())(";
			std::string expectedResult = "NO";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_BalancedBrackets_Case8)
		{
			std::string inputStr = "([[)";
			std::string expectedResult = "NO";

			std::string result = kata_practice::IsBalanced(inputStr);
			Assert::AreEqual(expectedResult, result);
		}

		//failed tests 
		//}][}}(}][))]
		//	[](){()}
		//	()
		//		({}([][]))[]()
		//	{)[](}]}]}))}(())(
		//		([[)
		//expected result 
		//NO
		//YES
		//YES
		//YES
		//NO
		//NO

	};

	TEST_CLASS(CppKataTest_JumpOnTheClouds)
	{
	public:
		
		TEST_METHOD(CppKataTest_JumpOnTheClouds_Sample0)
		{
			std::vector<int> clouds = { 0, 0, 1, 0, 0, 1, 0 };
			int expectedResult = 4;

			int result = kata_practice::jumpingOnClouds(clouds);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_JumpOnTheClouds_Sample1)
		{
			std::vector<int> clouds = { 0, 0, 0, 0, 1, 0 };
			int expectedResult = 3;

			int result = kata_practice::jumpingOnClouds(clouds);
			Assert::AreEqual(expectedResult, result);
		}
	};

	TEST_CLASS(CppKataTest_MinimumDistance)
	{
	public:

		TEST_METHOD(CppKataTest_MinimumDistance_EmptyArray)
		{
			std::vector<int> clouds = {};
			int expectedResult = -1;

			int result = kata_practice::minimumDistances(clouds);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_MinimumDistance_OneMemberArray)
		{
			std::vector<int> clouds = { 1 };
			int expectedResult = -1;

			int result = kata_practice::minimumDistances(clouds);
			Assert::AreEqual(expectedResult, result);
		}
		
		TEST_METHOD(CppKataTest_MinimumDistance_TwoDifferentMemberArray)
		{
			std::vector<int> clouds = { 1, 2 };
			int expectedResult = -1;

			int result = kata_practice::minimumDistances(clouds);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_MinimumDistance_TwoSameMemberArray)
		{
			std::vector<int> clouds = { 1, 1 };
			int expectedResult = 1;

			int result = kata_practice::minimumDistances(clouds);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_MinimumDistance_Sample1)
		{
			std::vector<int> clouds = { 1,0,5,23,5,3,1 };
			int expectedResult = 2;

			int result = kata_practice::minimumDistances(clouds);
			Assert::AreEqual(expectedResult, result);
		}
	};

	TEST_CLASS(CppKataTest_RepeatedStrings)
	{
	public:

		TEST_METHOD(CppKataTest_RepeatedStrings_EmptyString)
		{
			std::string str{ "" };
			long repeatNumber = 10;
			long expectedResult = 0;

			int result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_NoRepeats)
		{
			std::string str{ "aaa" };
			long repeatNumber = 0;
			long expectedResult = 0;

			int result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_NoASymbol)
		{
			std::string str{ "cd" };
			long repeatNumber = 10;
			long expectedResult = 0;

			int result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(CppKataTest_RepeatedStrings_SimpleString)
		{
			std::string str{ "aba" };
			long repeatNumber = 10;
			long expectedResult = 7;

			int result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}
		
		TEST_METHOD(CppKataTest_RepeatedStrings_LongString)
		{
			std::string str{ "a" };
			long repeatNumber = 1000000000000;
			long expectedResult = 1000000000000;

			int result = kata_practice::repeatedString(str, repeatNumber);
			Assert::IsTrue(expectedResult == result);
		}
	};

	TEST_CLASS(CppKataTest_EqualStacks)
	{
	public:

		TEST_METHOD(CppKataTest_EqualStacks_Empty)
		{
			std::vector<int> s1 = {};
			std::vector<int> s2 = {};
			std::vector<int> s3 = {};
			int expectedResult = 0;

			int result = kata_practice::equalStacks(s1, s2, s3);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_EqualStacks_Equal)
		{
			std::vector<int> s1 = {1};
			std::vector<int> s2 = {1};
			std::vector<int> s3 = {1};
			int expectedResult = 1;

			int result = kata_practice::equalStacks(s1, s2, s3);
			Assert::AreEqual(expectedResult, result);
		}

		TEST_METHOD(CppKataTest_EqualStacks_Case1)
		{
			std::vector<int> s1 = { 3, 2, 1, 1, 1 };
			std::vector<int> s2 = { 4, 3, 2 };
			std::vector<int> s3 = { 1, 1, 4, 1 };
			int expectedResult = 5;

			int result = kata_practice::equalStacks(s1, s2, s3);
			Assert::AreEqual(expectedResult, result);
		}

		/*TEST_METHOD(CppKataTest_JumpOnTheClouds_Sample1)
		{
			std::vector<int> clouds = { 0, 0, 0, 0, 1, 0 };
			int expectedResult = 3;

			int result = kata_practice::jumpingOnClouds(clouds);
			Assert::AreEqual(expectedResult, result);
		}*/
	};

}


/*
Minimal Test Class Template

namespace CppKataTest
{
	BEGIN_TEST_MODULE_ATTRIBUTE()
		TEST_MODULE_ATTRIBUTE(L"Date", L"2019/11/06")
		END_TEST_MODULE_ATTRIBUTE()

		TEST_MODULE_INITIALIZE(ModuleInitialize)
	{
		Logger::WriteMessage("In Module Initialize");
	}

	TEST_MODULE_CLEANUP(ModuleCleanup)
	{
		Logger::WriteMessage("In Module Cleanup");
	}

	TEST_CLASS(CppKataTest_KarateChop)
	{
	public:

		CppKataTest_KarateChop()
		{
			Logger::WriteMessage("In CppKataTest_KarateChop");
		}

		~CppKataTest_KarateChop()
		{
			Logger::WriteMessage("In ~CppKataTest_KarateChop");
		}

		TEST_CLASS_INITIALIZE(CppKataTest_KarateChop_ClassInitialize)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Class Initialize");
		}

		TEST_CLASS_CLEANUP(CppKataTest_KarateChop_ClassCleanup)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Class Cleanup");
		}

		TEST_METHOD_INITIALIZE(CppKataTest_KarateChop_MethodInitialize)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Method Initialize");
		}

		TEST_METHOD_CLEANUP(CppKataTest_KarateChop_MethodCleanup)
		{
			Logger::WriteMessage("In CppKataTest_KarateChop Method Cleanup");
		}

		BEGIN_TEST_METHOD_ATTRIBUTE(KarateChop_Simple01)
			TEST_OWNER(L"NamTserof")
			TEST_PRIORITY(1)
		END_TEST_METHOD_ATTRIBUTE()

		TEST_METHOD(KarateChop_Simple01)
		{
			Logger::WriteMessage("In KarateChop_Simple01");
			Assert::AreEqual(0, 0);
		}

		BEGIN_TEST_METHOD_ATTRIBUTE(KarateChop_Simple02)
			TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()

		TEST_METHOD(KarateChop_Simple02)
		{
			Logger::WriteMessage("In KarateChop_Simple02");
			Assert::Fail(L"Fail");
		}
	};

}

*/