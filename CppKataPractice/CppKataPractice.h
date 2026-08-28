#pragma once

#include <vector>
#include <string>

namespace kata_practice
{
	int ChopAndFindNumber(int numberToFind, std::vector<int>& ArrayToTraverse);

	int ChopAndFindNumber(int numberToFind, int* ArrayToTraverse, int ArrayLength);

	std::vector<int> CutTheSticks(std::vector<int> arr);
	
	std::string IsBalanced(std::string s);

	int jumpingOnClouds(std::vector<int> c);

	int minimumDistances(std::vector<int> a);

	long long repeatedString(std::string s, long long n);

	int equalStacks(std::vector<int> h1, std::vector<int> h2, std::vector<int> h3);

	long long taumBday(int b, int w, int bc, int wc, int z);
}