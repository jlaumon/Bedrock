// SPDX-License-Identifier: MPL-2.0
#pragma once

// Equivalent to std::integer_sequence
template <typename taInt, taInt... taValues>
struct IntegerSequence
{
	static constexpr int Size() noexcept { return sizeof...(taValues); }
};

// Equivalent to std::make_integer_sequence
template <typename taInt, taInt taCount>
using MakeIntegerSequence = __make_integer_seq<IntegerSequence, taInt, taCount>;
