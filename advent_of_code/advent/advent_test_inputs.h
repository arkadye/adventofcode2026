#pragma once

#include <sstream>
#include <string_view>

namespace advent
{
	namespace combine_inputs_internal
	{
		inline std::string impl(std::string_view joiner, std::ostringstream& collector)
		{
			return collector.str();
		}

		template <typename...StringViews>
		inline std::string impl(std::string_view joiner, std::ostringstream& collector, std::string_view next_string, StringViews...remaining)
		{
			collector << joiner << next_string;
			return impl(joiner, collector,remaining...);
		}
	}

	template <std::size_t NUM_NEWLINES, typename...StringViews>
	inline std::string combine_inputs(std::string_view first_string, StringViews...remaining)
	{
		std::ostringstream collector;
		std::string joiner(NUM_NEWLINES, '\n');
		collector << first_string;
		return combine_inputs_internal::impl(joiner, collector, remaining...);
	}
}

/*

Define inline definitions of test inputs here for use in the testcases.

For example:

constexpr const char* TEST_ONE_A = "test1_input";

Use can also combine strings together with combine_inputs, for example, which will also add newlines automatically using the template parameter to decide how many:

constexpr const char* TEST_ONE_B = "test2";
static const auto TEST_ONE = advent::combine_inputs<2>(TEST_ONE_A, TEST_ONE_B);
will set TEST_ONE to "test1_input\n\ntest2"

*/

constexpr const char* TEST_THREE_A = R"(#...#
.....
.....
.....
#...#)";

constexpr const char* TEST_THREE_B = R"(.#..#
.....
.....
.#..#
.....)";

constexpr const char* TEST_THREE_C = R"(.....
.....
.##..
.##..
.....)";

constexpr const char* TEST_THREE_D = R"(#.###
.##.#
##.##
.#.#.
.##.#)";

constexpr const char* TEST_THREE_E = R"(#..#
.##.
.##.
#..#)";

constexpr const char* TEST_THREE_F = R"(#...#
.....
..#.#
.....
#.#.#)";

constexpr const char* TEST_THREE_G = R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)";

constexpr const char* TEST_THREE_H = R"(.##..
.##.#
.....
#.##.
..##.)";


constexpr const char* TEST_THREE_I = R"(#.#.#
.....
#.#.#
.....
#.#.#)";

constexpr const char* TEST_THREE_J = R"(#####
#####
#####
#####
#####)";

constexpr const char* TEST_THREE_K = R"(#...#
.....
.....
.....
#...#)";

constexpr const char* TEST_THREE_L = R"(.#...
....#
.....
#....
...#.)";

constexpr const char* TEST_THREE_M = R"(..#..
.....
#...#
.....
..#..)";

constexpr const char* TEST_THREE_N = R"(....#..
.......
#......
.......
......#
.......
..#....)";

constexpr const char* TEST_THREE_O = R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)";

constexpr const char* TEST_THREE_P = R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)";

constexpr const char* TEST_THREE_Q = R"(#.###
.##.#
##.##
.#.#.
.##.#)";

constexpr const char* TEST_THREE_R = R"(#######
#######
#######
#######
#######
#######
#######)";