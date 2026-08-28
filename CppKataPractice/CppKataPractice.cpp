// CppKataPractice.cpp : This file contains the 'main' function. Program execution begins and ends there.
// About Kata: http://codekata.com/kata/kata01-supermarket-pricing/

#include <iostream>
#include <stack>
#include <algorithm>

#include "CppKataPractice.h"

namespace kata_practice
{
	int FindElementInSubArray(int elementToFind, std::vector<int>& arrayToSearch, int startIndex, int endIndex)
	{
		int arrayLength = endIndex - startIndex;
		if (arrayLength == 0)
		{
			return -1;
		}
		if (arrayLength == 1)
		{
			return (arrayToSearch[startIndex] == elementToFind) ? startIndex : -1;
		}

		int middleIndex = startIndex + arrayLength / 2;
		if (arrayToSearch[middleIndex] > elementToFind)
		{
			return FindElementInSubArray(elementToFind, arrayToSearch, 0, middleIndex);
		}
		else if (arrayToSearch[middleIndex] < elementToFind)
		{
			return FindElementInSubArray(elementToFind, arrayToSearch, middleIndex, endIndex);
		}
		else if (arrayToSearch[middleIndex] == elementToFind)
		{
			return middleIndex;
		}

		return -1;
	}

	//always return -1 if can't find the number
	int ChopAndFindNumber(int numberToFind, std::vector<int>& ArrayToTraverse)
	{
		if (ArrayToTraverse.size() == 0)
		{
			return -1;
		}
		if (ArrayToTraverse.size() == 1)
		{
			return (ArrayToTraverse[0] == numberToFind) ? 0 : -1;
		}

		return FindElementInSubArray(numberToFind, ArrayToTraverse, 0, (int)ArrayToTraverse.size());
	}

	int FindElementInSubArray(int elementToFind, int* arrayToSearch, int startIndex, int endIndex)
	{
		int arrayLength = endIndex - startIndex;

		if (arrayLength == 0 || arrayToSearch == nullptr)
			return -1;

		if (arrayLength == 1)
		{
			return arrayToSearch[0] == elementToFind ? 0 : -1;
		}

		int middleIndex = startIndex + arrayLength / 2;
		if (arrayToSearch[middleIndex] > elementToFind)
		{
			return FindElementInSubArray(elementToFind, arrayToSearch, startIndex, middleIndex);
		}
		else if (arrayToSearch[middleIndex] < elementToFind)
		{
			return FindElementInSubArray(elementToFind, arrayToSearch, middleIndex, endIndex);
		}
		else if (arrayToSearch[middleIndex] == elementToFind)
		{
			return middleIndex;
		}

		return -1;
	}

	int ChopAndFindNumber(int numberToFind, int* ArrayToTraverse, int ArrayLength)
	{
		if (ArrayLength == 0 || ArrayToTraverse == nullptr)
			return -1;

		if (ArrayLength == 1)
		{
			return ArrayToTraverse[0] == numberToFind ? 0 : -1;
		}

		return FindElementInSubArray(numberToFind, ArrayToTraverse, 0, ArrayLength);
	}

	std::vector<int> CutTheSticks(std::vector<int> arr)
	{
		std::vector<int> Result;

		if (arr.empty())
			return Result;

		if (arr.size() == 1)
		{
			Result.push_back(1);
			return Result;
		}

		while (true)
		{
			//find smalest stick
			int smallestStick = arr[0];
			for (int i = 1; i < arr.size(); i++)
			{
				if (arr[i] <= 0)
					continue;

				if (smallestStick == 0)
					smallestStick = arr[i];

				smallestStick = smallestStick < arr[i] ? smallestStick : arr[i];
			}

			//cut all sticks
			int numberCutted = 0;
			for (int i = 0; i < arr.size(); i++)
			{
				if (arr[i] > 0)
				{
					arr[i] -= smallestStick;
					numberCutted++;
				}
			}

			//report amount of sticks left
			if (numberCutted > 0)
				Result.push_back(numberCutted);
			else
				return Result;
		}
	}

	std::string IsBalanced(std::string s)
	{
		if (s.empty())
			return "YES";

		if (s.size() == 1)
			return "NO";

		std::stack<char> bracketsStack;

		for (int i = 0; i < s.size(); i++)
		{
			if (s[i] == '{' || s[i] == '[' || s[i] == '(')
			{
				bracketsStack.push(s[i]);
			}
			else if (s[i] == '}' || s[i] == ']' || s[i] == ')')
			{
				if (bracketsStack.empty())
					return "NO";

				char openBracket = bracketsStack.top();
				bracketsStack.pop();
				if (openBracket == '{')
				{
					if (s[i] != '}')
						return "NO";
				}
				else if (openBracket == '[')
				{
					if (s[i] != ']')
						return "NO";
				}
				else if (openBracket == '(')
				{
					if (s[i] != ')')
						return "NO";
				}
				else
				{
					return "NO";
				}
			}
		}

		if (bracketsStack.empty())
		{
			return "YES";
		}
		else
		{
			return "NO";
		}

		return "UNKNOWN";
	}

	int jumpingOnClouds(std::vector<int> c)
	{
		const int CumulusCloud = 0;
		const int ThunderheadCloud = 1;

		int stepsCount = 0;
		int currentPosition = 0;
		int nextPosition = 0;

		//try to find next position
		while (currentPosition < c.size() - 1)
		{
			nextPosition = currentPosition + 2;
			if (c[nextPosition] == ThunderheadCloud)
			{
				nextPosition = currentPosition + 1;
			}

			currentPosition = nextPosition;
			stepsCount++;
		}

		return stepsCount;
	}

	int minimumDistances(std::vector<int> a)
	{
		if (a.size() == 0 || a.size() == 1)
			return -1;

		auto minimumDistance = INT_MAX;
		for (int i = 0; i < a.size(); i++)
		{
			auto startValue = a[i];
			for (int j = i + 1; j < a.size(); j++)
			{
				if (startValue == a[j])
				{
					auto distance = j - i;
					minimumDistance = distance < minimumDistance ? distance : minimumDistance;

					break;
				}
			}
		}

		return minimumDistance == INT_MAX ? -1 : minimumDistance;
	}

	long long repeatedString(std::string s, long long n)
	{
		if (s.size() == 0 || n == 0)
			return 0;

		char ASymbol = 'a';
		long long numAs = 0;
		for (int i = 0; i < s.size(); i++)
		{
			if (s[i] == ASymbol)
				numAs++;
		}

		if (numAs == 0)
			return 0;

		long long numSubstrings = n / s.size();
		long long leftOvers = n % s.size();

		numAs = numAs * numSubstrings;
		for (int i = 0; i < leftOvers; i++)
		{
			if (s[i] == ASymbol)
				numAs++;
		}

		return numAs;
	}

	int equalStacks(std::vector<int> h1, std::vector<int> h2, std::vector<int> h3)
	{
		if (h1.empty() || h2.empty() || h3.empty())
			return 0;

		auto calculateHeights = [](const std::vector<int>& inArray, std::vector<int>& outArray) {
			int height = 0;
			for (int i = inArray.size() - 1; i >= 0; i--)
			{
				height += inArray[i];
				outArray.push_back(height);
			}
			};

		std::vector<int> s1_heights = {};
		calculateHeights(h1, s1_heights);

		std::vector<int> s2_heights = {};
		calculateHeights(h2, s2_heights);

		std::vector<int> s3_heights = {};
		calculateHeights(h3, s3_heights);

		int height = 0;
		for (int i = 0; i < s1_heights.size(); i++)
		{
			//search in s2,
			int s2_height = 0;
			if (std::find(s2_heights.begin(), s2_heights.end(), s1_heights[i]) != s2_heights.end())
			{
				s2_height = s1_heights[i];
			}
			//search in s3 
			int s3_height = 0;
			if (std::find(s3_heights.begin(), s3_heights.end(), s1_heights[i]) != s3_heights.end())
			{
				s3_height = s1_heights[i];
			}

			if (s2_height == s3_height)
			{
				if (s2_height > height)
				{
					height = s2_height;
				}
			}
		}

		return height;
	}

	long long taumBday(int b, int w, int bc, int wc, int z)
	{
		if (b == 0 && w == 0)
			return 0;

		bool IsConvertToWhiteCheaper = wc > bc + z;
		bool IsConvertToBlackCheaper = bc > wc + z;

		long long BetterWC = IsConvertToWhiteCheaper ? bc + z : wc;
		long long BetterBC = IsConvertToBlackCheaper ? wc + z : bc;

		return b * BetterBC + w * BetterWC;
	}
}

//int main()
//{
//    std::cout << "Hello World!\n";
//}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
