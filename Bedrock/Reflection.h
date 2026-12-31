// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <Bedrock/ReflectionDetails.h>


// Reflection for simple aggregates, using structured bindings. Similar to Boost.PFR.
//
// Supported types: aggregates with no base class, reference members, bit-fields or C arrays.
// Fields constructible from anything may also break the field count.


// Return the number of fields in an aggregate.
template <typename taType, typename... taArgs>
consteval int gGetFieldCount()
{
	static_assert(cIsAggregate<taType>, "Only aggregates can be reflected");

	using Type = RemoveCV<taType>;

	// This works by trying longer and longer brace initializations to figure out how many fields there are.
	// SomeClass{ AnyField{} }											// OK
	// SomeClass{ AnyField{}, AnyField{} }								// OK
	// SomeClass{ AnyField{}, AnyField{}, AnyField{} }					// OK
	// SomeClass{ AnyField{}, AnyField{}, AnyField{}, AnyField{} }		// Error: too many initializers
	if constexpr (requires { Type{ taArgs{}..., Details::AnyField{} }; })
		return gGetFieldCount<Type, taArgs..., Details::AnyField>();
	else
		return sizeof...(taArgs);
}


// Call inFunction on each field of ioObject, in declaration order.
template <typename taType, typename taFunction>
constexpr void gForEachField(taType& ioObject, taFunction&& inFunction)
{
	Details::gApplyFields(ioObject, [&](auto&... ioFields) { (inFunction(ioFields), ...); });
}

 
// Return the name of a field.
template <typename taType>
constexpr StringView gGetFieldName(int inIndex)
{
	using Type = RemoveCV<taType>;

	constexpr int cCount = gGetFieldCount<Type>();
	gBoundsCheck(inIndex, cCount);
	return Details::FieldNameTable<Type, MakeIntegerSequence<int, cCount>>::cNames[inIndex];
}


// Call inFunction(name, field) on each field of ioObject, in declaration order.
template <typename taType, typename taFunction>
constexpr void gForEachNamedField(taType& ioObject, taFunction&& inFunction)
{
	int index = 0;
	gForEachField(ioObject, [&](auto& ioField) { inFunction(gGetFieldName<taType>(index++), ioField); });
}
