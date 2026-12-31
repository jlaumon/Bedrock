// SPDX-License-Identifier: MPL-2.0
#include <Bedrock/IntegerSequence.h>
#include <Bedrock/TypeTraits.h>

static_assert(cIsSame<MakeIntegerSequence<int, 0>, IntegerSequence<int>>);
static_assert(cIsSame<MakeIntegerSequence<int, 1>, IntegerSequence<int, 0>>);
static_assert(cIsSame<MakeIntegerSequence<int, 5>, IntegerSequence<int, 0, 1, 2, 3, 4>>);
static_assert(cIsSame<MakeIntegerSequence<unsigned, 4>, IntegerSequence<unsigned, 0, 1, 2, 3>>);
static_assert(MakeIntegerSequence<int, 1024>::Size() == 1024);
