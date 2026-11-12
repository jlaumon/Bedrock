// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <Bedrock/Move.h>


// Equivalent to std::swap
template <typename taType>
constexpr void gSwap(taType& ioA, taType& ioB)
{
	taType temp = gMove(ioA);
	ioA = gMove(ioB);
	ioB = gMove(temp);
}

