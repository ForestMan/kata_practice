#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
	TEST_CLASS(CppKataTest_TaumBday)
	{
	public:

		TEST_METHOD(KarateChop_TaumBday_NoGifts)
		{
			int b=0, w=0, bc=1, wc=1, z=1;
			long long expectedResult = 0;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_OnlyB)
		{
			int b = 2, w = 0, bc = 1, wc = 1, z = 1;
			long long expectedResult = 2;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_OnlyW)
		{
			int b = 0, w = 2, bc = 2, wc = 1, z = 1;
			long long expectedResult = 2;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_OnlyBWithConvert)
		{
			int b = 2, w = 0, bc = 3, wc = 1, z = 1;
			long long expectedResult = 4;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_OnlyWWithConvert)
		{
			int b = 0, w = 2, bc = 1, wc = 3, z = 1;
			long long expectedResult = 4;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_Case1)
		{
			int b = 10, w = 10, bc = 1, wc = 1, z = 1;
			long long expectedResult = 20;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_Case2)
		{
			int b = 5, w = 9, bc = 2, wc = 3, z = 4;
			long long expectedResult = 37;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_Case3)
		{
			int b = 3, w = 6, bc = 9, wc = 1, z = 1;
			long long expectedResult = 12;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_Case4)
		{
			int b = 7, w = 7, bc = 4, wc = 2, z = 1;
			long long expectedResult = 35;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		TEST_METHOD(KarateChop_TaumBday_Case5)
		{
			int b = 3, w = 3, bc = 1, wc = 9, z = 2;
			long long expectedResult = 12;

			long long result = kata_practice::taumBday(b, w, bc, wc, z);
			Assert::IsTrue(expectedResult == result);
		}

		//TEST_METHOD(KarateChop_SimpleCase123)
		//{
		//	std::vector<int> sticks{ 1,2,3 };
		//	std::vector<int> expectedResult{ 3, 2, 1 };

		//	std::vector<int> result = kata_practice::CutTheSticks(sticks);
		//	Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		//}

		//TEST_METHOD(KarateChop_Case2)
		//{
		//	std::vector<int> sticks{ 5, 4, 4, 2, 2, 8 };
		//	std::vector<int> expectedResult{ 6, 4, 2, 1 };

		//	std::vector<int> result = kata_practice::CutTheSticks(sticks);
		//	Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		//}

		//TEST_METHOD(KarateChop_Case3)
		//{
		//	std::vector<int> sticks{ 1, 2, 3, 4, 3, 3, 2, 1 };
		//	std::vector<int> expectedResult{ 8, 6, 4, 1 };

		//	std::vector<int> result = kata_practice::CutTheSticks(sticks);
		//	Assert::AreEqual((int)expectedResult.size(), (int)result.size());
		//}
	};
}