#include "advent2.h"
#include "advent/advent_utils.h"

#include <array>
#include <string_view>
#include <ranges>
#include <algorithm>
#include <numeric>

#include "utils/count_chars.h"

#ifdef FORCE_DAY2DBG
#define DAY2DBG 1
#else
#define ENABLE_DAY2DBG 1
#ifdef NDEBUG
#define DAY2DBG 0
#else
#define DAY2DBG ENABLE_DAY2DBG
#endif
#endif

#if DAY2DBG
	#include <iostream>
#endif

namespace
{
#if DAY2DBG
	std::ostream& log = std::cout;
#else
	struct {	template <typename T> auto& operator<<(const T&) const noexcept { return *this; } } log;
#endif
}

namespace
{
	constexpr std::string_view DATA = { "roygbv" };
	constexpr uint8_t NUM_COLORS = static_cast<uint8_t>(DATA.size());

	// We assume that all "roygbv" values can be represented in an unsigned format.
	static_assert(std::ranges::all_of(DATA, [](char c) {return c >= '\0'; }));

	uint8_t get_idx(char c)
	{
		const auto result = DATA.find(c);
		AdventCheck(result < NUM_COLORS);
		return static_cast<uint8_t>(result);
	}

	uint8_t get_distance(char from, char to)
	{
		const uint8_t from_idx = get_idx(from);
		const uint8_t to_idx = get_idx(to);
		const uint8_t offset = from_idx >= to_idx ? NUM_COLORS : 0u;
		AdventCheck(from_idx < (to_idx + offset));
		return to_idx + offset - from_idx;
	}

	using Memo = std::array<uint8_t, 0xFFFF>;
	constexpr uint8_t INVALID_ENTRY = std::numeric_limits<uint8_t>::max();

	int64_t get_path_length(char start, std::istream& input)
	{
		struct Data
		{
			int64_t distance;
			char location;
		};

		auto fold = [](Data l, char r)
		{
			l.distance += get_distance(l.location, r);
			l.location = r;
			return l;
		};

		auto promote = [](char loc)
		{
			return Data{ 0 , loc };
		};

		using ISS = std::istream_iterator<char>;
		const auto result = std::accumulate(ISS{ input }, ISS{}, promote(start), fold);

		return result.distance;
	}

	int64_t solve_p1(std::istream& input)
	{
		const auto result = get_path_length('r', input);
		return result;
	}
}

namespace
{
	using LocationCount = std::map<char, std::size_t>;

	LocationCount get_location_count(char start, std::istream& input)
	{
		LocationCount result = utils::count_instances<char, std::size_t>(input);
		++result[start];	// Add our starting position as well.
		return result;
	}

	int64_t solve_p2(std::istream& input)
	{
		char loc = 'r';
		LocationCount locations = get_location_count(loc, input);

		int64_t result = 0;
		while (!locations.empty())
		{
			auto current_it = locations.find(loc);
			if (current_it != end(locations)) // We have a number of visits to make.
			{
				result += (NUM_COLORS * (current_it->second - 1)); // -1 to avoid double-counting current location.
				locations.erase(current_it);
			}
			else
			{
				auto next_location = std::ranges::max_element(locations, {}, [loc](const auto& candidate)
				{
					return get_distance(loc, candidate.first);
				});
				result += get_distance(loc, next_location->first);
				loc = next_location->first;
			}
		}
		return result;
	}
}

ResultType testcase_two_a(std::istream& input)
{
	return solve_p1(input);
}

ResultType testcase_two_b(std::istream& input)
{
	return solve_p2(input);
}

ResultType advent_two_p1()
{
	auto input = advent::open_puzzle_input(2);
	return solve_p1(input);
}

ResultType advent_two_p2()
{
	auto input = advent::open_puzzle_input(2);
	return solve_p2(input);
}

#undef DAY2DBG
#undef ENABLE_DAY2DBG
