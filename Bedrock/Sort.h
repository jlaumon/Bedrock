// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <Bedrock/Move.h>


// Sort the [inBegin, inEnd) range using a predicate that returns true when its first argument belongs before its second.
// Uses insertion sort, which is simple and efficient for small ranges.
template <typename taIterator, typename taCompare>
constexpr void gSort(taIterator inBegin, taIterator inEnd, taCompare inCompare)
{
	if (inBegin == inEnd)
		return;

	for (auto it = inBegin + 1; it != inEnd; ++it)
	{
		auto value = gMove(*it);
		auto hole = it;

		while (hole != inBegin && inCompare(value, *(hole - 1)))
		{
			*hole = gMove(*(hole - 1));
			--hole;
		}

		*hole = gMove(value);
	}
}


// Sort the [inBegin, inEnd) range in ascending order.
template <typename taIterator>
constexpr void gSort(taIterator inBegin, taIterator inEnd)
{
	gSort(inBegin, inEnd, [](const auto& inA, const auto& inB) { return inA < inB; });
}


// Sort a container in ascending order.
constexpr void gSort(auto& ioContainer)
{
	gSort(ioContainer.Begin(), ioContainer.End());
}


// Sort a container using a predicate that returns true when its first argument belongs before its second.
constexpr void gSort(auto& ioContainer, const auto& inCompare)
{
	gSort(ioContainer.Begin(), ioContainer.End(), inCompare);
}

