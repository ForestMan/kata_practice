#pragma once

#include <vector>

namespace kata_practice
{
	int ChopAndFindNumber(int numberToFind, std::vector<int>& ArrayToTraverse);

	int ChopAndFindNumber(int numberToFind, int* ArrayToTraverse, int ArrayLength);

	std::vector<int> CutTheSticks(std::vector<int> arr);
	
	std::string IsBalanced(std::string s);

	int jumpingOnClouds(std::vector<int> c);
}