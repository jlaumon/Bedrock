// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <Bedrock/IntegerSequence.h>
#include <Bedrock/StringView.h>
#include <Bedrock/TypeTraits.h>


// Forward declarations.
template <typename taType, typename... taArgs>
consteval int gGetFieldCount();


namespace Details
{
	// Converts to any type. Only used inside requires expressions.
	struct AnyField
	{
		template <typename taType> operator taType() const;
	};


#define REFLECTION_CASE(count, ...)                 \
	else if constexpr (cCount == count)             \
	{                                               \
		auto& [__VA_ARGS__] = ioObject;             \
		return inFunction(__VA_ARGS__);             \
	}


// Call inFunction once, with all the fields of ioObject as arguments.
template <typename taType, typename taFunction>
constexpr decltype(auto) gApplyFields(taType& ioObject, taFunction&& inFunction)
{
	constexpr int cCount = gGetFieldCount<::RemoveCV<taType>>();

	if constexpr (cCount == 0)
	{
		return inFunction();
	}
	REFLECTION_CASE( 1, a)
	REFLECTION_CASE( 2, a, b)
	REFLECTION_CASE( 3, a, b, c)
	REFLECTION_CASE( 4, a, b, c, d)
	REFLECTION_CASE( 5, a, b, c, d, e)
	REFLECTION_CASE( 6, a, b, c, d, e, f)
	REFLECTION_CASE( 7, a, b, c, d, e, f, g)
	REFLECTION_CASE( 8, a, b, c, d, e, f, g, h)
	REFLECTION_CASE( 9, a, b, c, d, e, f, g, h, i)
	REFLECTION_CASE(10, a, b, c, d, e, f, g, h, i, j)
	REFLECTION_CASE(11, a, b, c, d, e, f, g, h, i, j, k)
	REFLECTION_CASE(12, a, b, c, d, e, f, g, h, i, j, k, l)
	REFLECTION_CASE(13, a, b, c, d, e, f, g, h, i, j, k, l, m)
	REFLECTION_CASE(14, a, b, c, d, e, f, g, h, i, j, k, l, m, n)
	REFLECTION_CASE(15, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o)
	REFLECTION_CASE(16, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p)
	REFLECTION_CASE(17, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q)
	REFLECTION_CASE(18, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r)
	REFLECTION_CASE(19, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s)
	REFLECTION_CASE(20, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t)
	REFLECTION_CASE(21, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u)
	REFLECTION_CASE(22, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v)
	REFLECTION_CASE(23, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w)
	REFLECTION_CASE(24, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x)
	REFLECTION_CASE(25, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y)
	REFLECTION_CASE(26, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z)
	REFLECTION_CASE(27, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa)
	REFLECTION_CASE(28, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab)
	REFLECTION_CASE(29, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac)
	REFLECTION_CASE(30, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad)
	REFLECTION_CASE(31, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, ae)
	REFLECTION_CASE(32, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, aa, ab, ac, ad, ae, af)
	else
	{
		static_assert(cCount <= 32, "Too many fields, add more REFLECTION_CASE");
	}
}


#undef REFLECTION_CASE


#ifdef __clang__
// Clang does not like the trick of leaving gFakeObject undefined.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wundefined-var-template"
#endif


	// Never defined (so it takes no space in the binary), only its address is used at compile time.
	template <typename taType>
	extern const taType gFakeObject;


	// Wrapper for the field pointer. Its only purpose is to make a '}' appear after the field name when
	// getting the function signature as a string. Without that, different compilers would need separate parsing code.
	template <typename taType>
	struct FieldPointer { const taType* mPointer; };


	// Get a FieldPointer for the field at index taIndex.
	template <int taIndex, typename taFirst, typename... taRest>
	constexpr auto gGetFieldPointer(const taFirst& inFirst, const taRest&... inRest)
	{
		if constexpr (taIndex == 0)
			return FieldPointer<taFirst>{ __builtin_addressof(inFirst) };
		else
			return gGetFieldPointer<taIndex - 1>(inRest...);
	}


	// Extract the member name from the signature of this function.
	// The returned view points into the signature, it is not null terminated.
	template <FieldPointer taPointer>
	consteval StringView gParseFieldName()
	{
#if defined(_MSC_VER) && !defined(__clang__)
		// Example (MSVC): "struct StringView __cdecl Details::gParseFieldName<struct Details::FieldPointer<int>{const int*:&Details::gFakeObject<struct FieldNameTest>->mFirst}>(void)"
		StringView signature = __FUNCSIG__;
#else
		// Example (Clang): "StringView Details::gParseFieldName() [taPointer = FieldPointer<int>{&gFakeObject.mFirst}]"
		StringView signature = __PRETTY_FUNCTION__;
#endif

		// The field name is right before the last '}'.
		signature = signature.SubStr(0, signature.FindLastOf("}"));

		// Find where the field name starts.
		auto is_identifier = [](char c) { return c == '_' || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); };
		int name_start = signature.Size();
		while (is_identifier(signature[name_start - 1]))
			--name_start;

		return signature.SubStr(name_start);
	}


	// Null terminated copy of a field name.
	template <int taSize>
	struct FieldName { char mData[taSize + 1] = {}; };


	// Copy a field name into a dedicated struct so that it's null terminated
	// and to avoid the full signature string to live in the binary.
	template <auto taPointer>
	consteval auto gCopyFieldName()
	{
		constexpr StringView name = gParseFieldName<taPointer>();

		FieldName<name.Size()> result;
		for (int i = 0; i < name.Size(); ++i)
			result.mData[i] = name[i];
		return result;
	}


	template <typename taType, int taIndex>
	inline constexpr auto cFieldName = gCopyFieldName<
		gApplyFields(gFakeObject<taType>, [](auto&... inFields) { return gGetFieldPointer<taIndex>(inFields...); })>();


#ifdef __clang__
#pragma clang diagnostic pop
#endif


	template <typename taType, typename taSequence>
	struct FieldNameTable;


	template <typename taType, int... taIndices>
	struct FieldNameTable<taType, IntegerSequence<int, taIndices...>>
	{
		// One extra entry to support empty structs.
		static constexpr StringView cNames[] = { cFieldName<taType, taIndices>.mData..., StringView() };
	};
}
