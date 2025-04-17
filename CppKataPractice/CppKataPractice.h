#pragma once

#include <vector>

namespace kata_practice
{
	int ChopAndFindNumber(int numberToFind, std::vector<int>& ArrayToTraverse);

	int ChopAndFindNumber(int numberToFind, int* ArrayToTraverse, int ArrayLength);

	std::vector<int> cutTheSticks(std::vector<int> arr);
}