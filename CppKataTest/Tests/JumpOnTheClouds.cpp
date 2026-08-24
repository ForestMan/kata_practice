#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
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
}