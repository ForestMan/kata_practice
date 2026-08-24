#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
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
}