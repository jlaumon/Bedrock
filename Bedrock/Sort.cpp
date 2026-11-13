// SPDX-License-Identifier: MPL-2.0
#include <Bedrock/Sort.h>
#include <Bedrock/Array.h>
#include <Bedrock/Random.h>
#include <Bedrock/Hash.h>
#include <Bedrock/Narrow.h>
#include <Bedrock/Test.h>


REGISTER_TEST("Sort")
{
	int values[] = { 5, 1, 4, 1, 3 };
	gSort(values, values + 5);
	TEST_TRUE(values[0] == 1);
	TEST_TRUE(values[1] == 1);
	TEST_TRUE(values[2] == 3);
	TEST_TRUE(values[3] == 4);
	TEST_TRUE(values[4] == 5);

	int descending[] = { 2, 5, 1, 4, 3 };
	gSort(descending, descending + 5, [](int inA, int inB) { return inA > inB; });
	TEST_TRUE(descending[0] == 5);
	TEST_TRUE(descending[1] == 4);
	TEST_TRUE(descending[2] == 3);
	TEST_TRUE(descending[3] == 2);
	TEST_TRUE(descending[4] == 1);

	Array<int, 4> container = { 4, 2, 3, 1 };
	gSort(container);
	TEST_TRUE(container[0] == 1);
	TEST_TRUE(container[1] == 2);
	TEST_TRUE(container[2] == 3);
	TEST_TRUE(container[3] == 4);

	int edge_cases[] = { 1, 3, 2, 4 };
	gSort(edge_cases, edge_cases);			// Empty range.
	gSort(edge_cases + 1, edge_cases + 2);	// Single-element range.
	gSort(edge_cases, edge_cases + 4);		// Already sorted.
	TEST_TRUE(edge_cases[0] == 1 && edge_cases[1] == 2 && edge_cases[2] == 3 && edge_cases[3] == 4);

	// All equal values is the worst case for some quicksorts, but introsort should fare better thanks to the heapsort fallback and median of 3 pivot selection.
	int equal_values[256];
	for (int& value : equal_values)
		value = 7;
	int comparison_count = 0;
	gSort(equal_values, equal_values + 256, [&](int inA, int inB)
	{
		++comparison_count;
		return inA < inB;
	});
	TEST_TRUE(comparison_count < 10000); // Arbitrary number but well under O(n^2)
	for (int value : equal_values)
		TEST_TRUE(value == 7);

	// Also try a large random array.
	Array<int, 1024> many_values;
	for (int i = 0; i < many_values.Size(); ++i)
		many_values[i] = gRand32(gNarrowCast<uint32>(gHash(i + 1))); // Note: +1 because gRand32(0) would use gGetTickCount for seed!
	gSort(many_values);
	for (int i = 1; i < many_values.Size(); ++i)
		TEST_TRUE(many_values[i - 1] <= many_values[i]);
};

