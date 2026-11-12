// SPDX-License-Identifier: MPL-2.0
#include <Bedrock/Sort.h>
#include <Bedrock/Array.h>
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
};

