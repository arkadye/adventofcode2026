#include "advent3.h"
#include "advent/advent_utils.h"

#include "utils/grid.h"

#ifdef FORCE_DAY3DBG
#define DAY3DBG 1
#else
#define ENABLE_DAY3DBG 1
#ifdef NDEBUG
#define DAY3DBG 0
#else
#define DAY3DBG ENABLE_DAY3DBG
#endif
#endif

#if DAY3DBG
#include <iostream>
#endif

namespace
{
#if DAY3DBG
	[[maybe_unused]] std::ostream& log = std::cout;
#else
	[[maybe_unused]] struct { template <typename T> auto& operator<<(const T&) const noexcept { return *this; } } log;
#endif
}

#include "utils/coords_iterators.h"

#include <ranges>
#include <numeric>

namespace
{
	enum class Tile
	{
		empty,
		tree
	};

	Tile parse_tile(char c)
	{
		switch (c)
		{
		case '.':
			return Tile::empty;
		case '#':
			return Tile::tree;
		default:
			break;
		}
		AdventCheck(false);
		return Tile::empty;
	}

	using Map = utils::grid<Tile>;
	using Coords = utils::coords;

	Map parse_map(std::istream& input)
	{
		return utils::grid_helpers::build(input, parse_tile);
	}

	enum class IsSquareResult
	{
		square,
		not_square,
		out_of_bounds
	};

	IsSquareResult is_square(const Map& map, const Coords& top_left, const Coords& side_vector)
	{
		AdventCheck(side_vector != Coords{});
		if (!map.is_on_grid(top_left)) { return IsSquareResult::out_of_bounds; }
		if (map.at(top_left) != Tile::tree) { return IsSquareResult::not_square; }

		const Coords top_right = top_left + side_vector;
		if (!map.is_on_grid(top_right)) { return IsSquareResult::out_of_bounds; }
		if (map.at(top_right) != Tile::tree) { return IsSquareResult::not_square; }

		const Coords down_vector = side_vector.rotate(utils::turn_dir::clockwise);

		const Coords bottom_right = top_right + down_vector;
		if (!map.is_on_grid(bottom_right)) { return IsSquareResult::out_of_bounds; }
		if (map.at(bottom_right) != Tile::tree) { return IsSquareResult::not_square; }

		const Coords bottom_left = top_left + down_vector;
		if (!map.is_on_grid(bottom_left)) { return IsSquareResult::out_of_bounds; }
		if (map.at(bottom_left) != Tile::tree) { return IsSquareResult::not_square; }

		return IsSquareResult::square;
	}

	int64_t count_squares_from_point(const Map& map, const Coords& top_left, bool allow_tilt)
	{
		int64_t result = 0;
		const Coords max_point = map.get_max_point();
		const Coords max_offset = max_point - top_left;
		for (int x = 1; x <= max_offset.x; ++x)
		{
			for (int y = 0; y <= max_offset.y; ++y)
			{
				if (!allow_tilt && y != 0) { break; }
				const Coords side_vector{ x,y };
				const IsSquareResult isr = is_square(map, top_left, side_vector);
				if (isr == IsSquareResult::square) { ++result; }
				if (isr == IsSquareResult::out_of_bounds) { break; }
			}
		}
		return result;
	}

	int64_t count_all_squares(const Map& map, bool allow_tilt)
	{
		auto count_fn = [&map, allow_tilt](const Coords& c)
			{
				return count_squares_from_point(map, c, allow_tilt);
			};


		const auto coord_view = utils::coords_iterators::get_range(map.top_left(), map.bottom_right());
		const auto count_view = std::views::transform(coord_view, count_fn);
		return std::ranges::fold_left(count_view, int64_t{0}, std::plus<int64_t>{});
	}

	int64_t solve_generic(std::istream& input, bool allow_tilt)
	{
		const Map map = parse_map(input);
		return count_all_squares(map, allow_tilt);
	}

	int64_t solve_p1(std::istream& input)
	{
		return solve_generic(input, false);
	}

	int64_t solve_p2(std::istream& input)
	{
		return solve_generic(input, true);
	}
}

ResultType testcase_three_a(std::istream& input)
{
	return solve_p1(input);
}

ResultType testcase_three_b(std::istream& input)
{
	return solve_p2(input);
}

ResultType advent_three_p1()
{
	auto input = advent::open_puzzle_input(3);
	return solve_p1(input);
}

ResultType advent_three_p2()
{
	auto input = advent::open_puzzle_input(3);
	return solve_p2(input);
}

#undef DAY3DBG
#undef ENABLE_DAY3DBG
