#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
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
			std::string expectedResult = "YES";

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
}