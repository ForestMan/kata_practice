#include "pch.h"
#include "CppUnitTest.h"
#include "CppKataPractice.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CppKataTest
{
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
}