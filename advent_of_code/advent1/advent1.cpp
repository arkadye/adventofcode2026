#include "advent1.h"
#include "advent/advent_utils.h"

#include <algorithm>
#include <numeric>
#include <map>
#include <vector>
#include <ranges>

#ifdef FORCE_DAY1DBG
#define DAY1DBG 1
#else
#define ENABLE_DAY1DBG 1
#ifdef NDEBUG
#define DAY1DBG 0
#else
#define DAY1DBG ENABLE_DAY1DBG
#endif
#endif

#if DAY1DBG
	#include <iostream>
#endif

namespace
{
#if DAY1DBG
	std::ostream& log = std::cout;
#else
	struct {	template <typename T> auto& operator<<(const T&) const noexcept { return *this; } } log;
#endif
}

namespace
{
	using ID = int;
	using Count = int;

	using IdToCountMap = std::map<ID, Count>;
	using IdToCount = std::pair<ID, Count>;

	constexpr int NUM_IDS_TO_TAKE = 3;

	IdToCountMap GetIdCount(std::istream& input)
	{
		// Use the fact that operator[] on no element creates a zero-initialized one
		IdToCountMap result;
		for (ID id : std::ranges::istream_view<ID>{ input })
		{
			++result[id];
		}
		return result;
	}

	int64_t solve_generic(std::istream& input, const auto& comparator)
	{
		const IdToCountMap id_counts = GetIdCount(input);
		std::vector<IdToCount> count_list(begin(id_counts), end(id_counts));

		AdventCheck(count_list.size() >= NUM_IDS_TO_TAKE);

		auto mid_it = begin(count_list) + NUM_IDS_TO_TAKE;

		auto SortByCount = [](const IdToCount& left, const IdToCount& right)
		{
			return left.second > right.second;
		};

		std::ranges::nth_element(count_list, mid_it, comparator, &IdToCount::second);
		
		auto top_elems_view = count_list | std::views::take(3) | std::views::transform(&IdToCount::first);

		auto opt_res = std::ranges::fold_left_first(top_elems_view, std::multiplies<ID>{});
		return *opt_res;
	}

	int64_t solve_p1(std::istream& input)
	{
		return solve_generic(input, std::greater<Count>{});
	}

	int64_t solve_p2(std::istream& input)
	{
		return solve_generic(input, std::less<Count>{});
	}
}

namespace
{
	constexpr const char* TEST_ONE_A = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";
}

ResultType testcase_one_a()
{
	std::istringstream input(TEST_ONE_A);
	return solve_p1(input);
}

ResultType testcase_one_b()
{
	std::istringstream input(TEST_ONE_A);
	return solve_p2(input);
}

ResultType advent_one_p1()
{
	auto input = advent::open_puzzle_input(1);
	return solve_p1(input);
}

ResultType advent_one_p2()
{
	auto input = advent::open_puzzle_input(1);
	return solve_p2(input);
}

#undef DAY1DBG
#undef ENABLE_DAY1DBG
