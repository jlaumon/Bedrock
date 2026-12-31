// SPDX-License-Identifier: MPL-2.0
#include <Bedrock/Reflection.h>
#include <Bedrock/Test.h>


struct FieldNameTest { int mFirst; float mSecond; bool THIRD_ = true; };
struct EmptyReflectionTest {};
struct SingleReflectionTest { int mValue; };

static_assert(gGetFieldCount<EmptyReflectionTest>() == 0);
static_assert(gGetFieldCount<SingleReflectionTest>() == 1);
static_assert(gGetFieldCount<FieldNameTest>() == 3);
static_assert(gGetFieldCount<const FieldNameTest>() == 3);
static_assert(gGetFieldCount<volatile FieldNameTest>() == 3);

static_assert(gGetFieldName<FieldNameTest>(0) == "mFirst");
static_assert(gGetFieldName<FieldNameTest>(1) == "mSecond");
static_assert(gGetFieldName<FieldNameTest>(2) == "THIRD_");


REGISTER_TEST("Reflection")
{
	FieldNameTest object = { 7, 2.5f, false };
	int count = 0;
	gForEachNamedField(object, [&](StringView inName, auto& ioField)
	{
		switch (count)
		{
		case 0: TEST_TRUE(inName == "mFirst"); break;
		case 1: TEST_TRUE(inName == "mSecond"); break;
		case 2: TEST_TRUE(inName == "THIRD_"); break;
		default: gAssert(false);
		}

		++count;
		ioField = {};
	});
	TEST_TRUE(count == 3);
	TEST_TRUE(object.mFirst == 0);
	TEST_TRUE(object.mSecond == 0.0f);
	TEST_FALSE(object.THIRD_);

	const FieldNameTest read_only = { 7, 2.5f, true };
	count = 0;
	gForEachField(read_only, [&]<typename taType>(taType& inField)
	{
		static_assert(cIsConst<RemoveReference<taType>>);
		++count;
	});
	TEST_TRUE(count == 3);
};
