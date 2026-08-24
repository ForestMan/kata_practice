#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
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
			std::vector<int> s1 = { 1 };
			std::vector<int> s2 = { 1 };
			std::vector<int> s3 = { 1 };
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
	};
}