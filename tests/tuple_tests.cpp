#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <string>
#include <type_traits>

#include "tuple_lib/tuple.h"

using tuple_lib::Tuple;
using tuple_lib::get;
using tuple_lib::make_tuple;
using tuple_lib::print_tuple;

TEST(TupleBasics, EmptyTupleHasZeroSize)
{
    Tuple<> tuple;

    EXPECT_EQ(tuple.size(), 0U);
    EXPECT_TRUE(std::is_empty_v<Tuple<>>);
}

TEST(TupleBasics, SingleElementStoresHead)
{
    Tuple<int> tuple(10);

    EXPECT_EQ(tuple.head(), 10);
    EXPECT_EQ(get<0>(tuple), 10);
}

TEST(TupleBasics, MultipleTypesAreStoredInOrder)
{
    Tuple<int, double, std::string> tuple(7, 2.5, "hello");

    EXPECT_EQ(get<0>(tuple), 7);
    EXPECT_DOUBLE_EQ(get<1>(tuple), 2.5);
    EXPECT_EQ(get<2>(tuple), "hello");
}

TEST(TupleBasics, ConstTupleKeepsReadOnlyAccess)
{
    const Tuple<int, std::string> tuple(5, "const");

    static_assert(std::is_same_v<decltype(get<0>(tuple)), const int&>);
    EXPECT_EQ(get<0>(tuple), 5);
    EXPECT_EQ(get<1>(tuple), "const");
}

TEST(TupleBasics, GetReturnsMutableReference)
{
    Tuple<int, std::string> tuple(1, "old");

    get<0>(tuple) = 100;
    get<1>(tuple) = "new";

    EXPECT_EQ(get<0>(tuple), 100);
    EXPECT_EQ(get<1>(tuple), "new");
}

TEST(TupleBasics, TailReturnsRemainingTuple)
{
    Tuple<int, char, bool> tuple(1, 'x', true);
    auto& tail = tuple.tail();

    EXPECT_EQ(tail.head(), 'x');
    EXPECT_TRUE(get<1>(tail));
}

TEST(TupleBasics, MakeTupleDecaysArgumentTypes)
{
    const char text[] = "array";
    auto tuple = make_tuple(10, text);

    static_assert(std::is_same_v<decltype(tuple), Tuple<int, const char*>>);
    EXPECT_EQ(get<0>(tuple), 10);
    EXPECT_STREQ(get<1>(tuple), "array");
}

TEST(TupleBasics, PrintTupleUsesAllElements)
{
    Tuple<int, std::string, double> tuple(1, "word", 2.5);
    std::ostringstream out;

    print_tuple(tuple, out);

    EXPECT_EQ(out.str(), "(1, word, 2.5)");
}

TEST(TupleBasics, PrintEmptyTuple)
{
    Tuple<> tuple;
    std::ostringstream out;

    print_tuple(tuple, out);

    EXPECT_EQ(out.str(), "()");
}

TEST(TupleBasics, DefaultConstructsDefaultConstructibleTypes)
{
    Tuple<int, std::string, bool> tuple;

    EXPECT_EQ(get<0>(tuple), 0);
    EXPECT_TRUE(get<1>(tuple).empty());
    EXPECT_FALSE(get<2>(tuple));
}

TEST(TupleBasics, SupportsMoveOnlyTypes)
{
    auto tuple = make_tuple(std::make_unique<int>(55));

    ASSERT_NE(get<0>(tuple), nullptr);
    EXPECT_EQ(*get<0>(tuple), 55);
}

TEST(TupleBasics, TupleTraitsExposeSizeAndTypes)
{
    static_assert(tuple_lib::tuple_size_v<Tuple<int, char, double>> == 3);
    static_assert(std::is_same_v<tuple_lib::tuple_element_t<1, Tuple<int, char, double>>, char>);

    SUCCEED();
}
