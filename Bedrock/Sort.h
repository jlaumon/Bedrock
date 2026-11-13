// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <Bedrock/Move.h>
#include <Bedrock/Swap.h>


// Sort the [inBegin, inEnd) range using insertion sort and a predicate that returns true when its first argument belongs before its second.
// Note: Insertion sort is very fast when the range is very small or when elements are almost sorted, 
// but is not a good generic sorting algorithm (O(n2) worst case).
template <typename taIterator, typename taCompare>
constexpr void gInsertionSort(taIterator inBegin, taIterator inEnd, taCompare&& inCompare)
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


// Sort the [inBegin, inEnd) range using a predicate that returns true when its first argument belongs before its second.
// This is a typical introsort implementation, it should be fast on average and also have a good worst case (O(n log n)).
template <typename taIterator, typename taCompare>
constexpr void gSort(taIterator inBegin, taIterator inEnd, taCompare&& inCompare)
{
	// Heapsort bounds the worst case work when partitioning gets unbalanced.
	auto heap_sort = [&inCompare](taIterator inBegin, taIterator inEnd)
	{
		auto count = inEnd - inBegin;
		auto sift_down = [&](auto inRoot, auto inCount)
		{
			while (inRoot * 2 + 1 < inCount)
			{
				auto child = inRoot * 2 + 1;
				if (child + 1 < inCount && inCompare(inBegin[child], inBegin[child + 1]))
					++child;
				if (!inCompare(inBegin[inRoot], inBegin[child]))
					return;
				gSwap(inBegin[inRoot], inBegin[child]);
				inRoot = child;
			}
		};

		for (auto root = count / 2; root > 0; )
			sift_down(--root, count);

		for (auto end = count; end > 1; )
		{
			--end;
			gSwap(inBegin[0], inBegin[end]);
			sift_down(0, end);
		}
	};

	// Note: a lambda cannot call itself, so pass it as the first parameter so we can recurse.
	auto introsort = [&inCompare, &heap_sort](auto& inSelf, taIterator inBegin, taIterator inEnd, int inDepth)
	{
		while (inEnd - inBegin > 16)
		{
			if (inDepth == 0)
			{
				heap_sort(inBegin, inEnd);
				return;
			}
			--inDepth;

			// Move the middle element to the end as the partition pivot.
			auto pivot = inEnd - 1;
			auto middle = inBegin + (inEnd - inBegin) / 2;
			if (inCompare(*middle, *inBegin))
				gSwap(*middle, *inBegin);
			if (inCompare(*pivot, *middle))
				gSwap(*pivot, *middle);
			if (inCompare(*middle, *inBegin))
				gSwap(*middle, *inBegin);
			gSwap(*middle, *pivot);

			auto boundary = inBegin;
			for (auto it = inBegin; it != pivot; ++it)
			{
				if (inCompare(*it, *pivot))
				{
					gSwap(*it, *boundary);
					++boundary;
				}
			}
			gSwap(*boundary, *pivot);

			// Recurse into the smaller side to limit the call stack depth.
			if (boundary - inBegin < inEnd - (boundary + 1))
			{
				inSelf(inSelf, inBegin, boundary, inDepth);
				inBegin = boundary + 1;
			}
			else
			{
				inSelf(inSelf, boundary + 1, inEnd, inDepth);
				inEnd = boundary;
			}
		}

		gInsertionSort(inBegin, inEnd, gForward<taCompare>(inCompare));
	};

	auto count = inEnd - inBegin;
	if (count < 2)
		return;

	int depth = 0;
	// TODO: add a gLog2
	for (auto remaining = count; remaining > 1; remaining /= 2)
		depth += 2;
	introsort(introsort, inBegin, inEnd, depth);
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

