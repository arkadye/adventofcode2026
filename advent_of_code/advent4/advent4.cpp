#include "advent4.h"
#include "advent/advent_utils.h"

#ifdef FORCE_DAY4DBG
#define DAY4DBG 1
#else
#define ENABLE_DAY4DBG 1
#ifdef NDEBUG
#define DAY4DBG 0
#else
#define DAY4DBG ENABLE_DAY4DBG
#endif
#endif

#if DAY4DBG
	#include <iostream>
#endif

namespace
{
#if DAY4DBG
	[[maybe_unused]] std::ostream& log = std::cout;
#else
	[[maybe_unused]] struct {	template <typename T> auto& operator<<(const T&) const noexcept { return *this; } } log;
#endif
}

#include <cstdint>
#include <string_view>
#include <ranges>
#include <algorithm>
#include <iterator>

#include "utils/small_vector.h"
#include "utils/int_range.h"

namespace
{
	// Interpret a barcode into bytes with six of the bits being one colour and "any color" setting all bits.
	// We can then check eight bytes for matches via a simply "&" instruction and checking the result == reference.

	using Color = uint8_t;

	constexpr Color get_color(char c)
	{
		constexpr std::string_view LOOKUP{ "roygbv" };
		if (c == '?')
		{
			return 0xFF;
		}

		const auto idx = LOOKUP.find(c);
		AdventCheck(idx < LOOKUP.size());
		return uint8_t{ 0b1 } << idx;
	}

	using ColorList = utils::small_vector<Color, 8>;

	class Barcode
	{
		ColorList data;
#if DAY4DBG
		[[maybe_unused]] std::string original_data;
#endif

		void check_and_update_instruction_candidate(ColorList& candidate, std::size_t offset) const
		{
			for (std::size_t idx = 0u; idx < candidate.size() && (offset + idx) < data.size(); ++idx)
			{
				const Color candidate_color = candidate[idx];
				const Color barcode_color = data[offset + idx];
				const Color merged_color = candidate_color & barcode_color;
				if (merged_color == 0u)
				{
					candidate.clear();
					return;
				}
				candidate[idx] = merged_color;
			}
		}

		ColorList try_get_instruction_list_with_len(std::size_t len) const
		{
			AdventCheck(len > 0u);
			ColorList candidate(len, get_color('?'));
			for (std::size_t offset = 0u; offset < data.size(); offset += len)
			{
				check_and_update_instruction_candidate(candidate, offset);

				// If the candidate has been emptied out, this indicates no match was possible.
				if (candidate.empty()) { break; }
			}
			return candidate;
		}

	public:
		void append_barcode(std::string_view barcode)
		{
			stdr::transform(barcode, std::back_inserter(data), get_color);
#if DAY4DBG
			original_data += std::string{ barcode };
#endif
		}

		void read_barcode(std::string_view barcode)
		{
#if DAY4DBG
			original_data.clear();
#endif
			data.clear();
			append_barcode(barcode);
		}

		ColorList get_shortest_instruction_list() const
		{
			for (auto len : utils::int_range<std::size_t>{ data.size() })
			{
				ColorList candidate = try_get_instruction_list_with_len(len + 1);
				if (!candidate.empty())
				{
					return candidate;
				}
			}
			AdventUnreachable();
			return ColorList{};
		}

		int64_t get_shortest_instruction_list_len() const
		{
			return static_cast<int64_t>(get_shortest_instruction_list().size());
		}
	};

	std::istream& operator>>(std::istream& is, Barcode& barcode)
	{
		std::string data;
		is >> data;
		barcode.read_barcode(data);
		return is;
	}

	int64_t solve_p1(std::istream& input)
	{
		auto input_view = stdv::istream<Barcode>(input) | stdv::transform(&Barcode::get_shortest_instruction_list_len);
		const int64_t result = stdr::fold_left(input_view, int64_t{ 0 }, std::plus<int64_t>{});
		return result;
	}
}

namespace
{
	int64_t solve_p2(std::istream& input)
	{
		auto fold_fn = [](Barcode left, const std::string right)
			{
				left.append_barcode(right);
				return left;
			};
		const Barcode barcode = stdr::fold_left(stdv::istream<std::string>(input), Barcode{}, fold_fn);
		return barcode.get_shortest_instruction_list_len();
	}
}

ResultType testcase_four_a(std::istream& input)
{
	return solve_p1(input);
}

ResultType testcase_four_b(std::istream& input)
{
	return solve_p2(input);
}

ResultType advent_four_p1()
{
	auto input = advent::open_puzzle_input(4);
	return solve_p1(input);
}

ResultType advent_four_p2()
{
	auto input = advent::open_puzzle_input(4);
	return solve_p2(input);
}

#undef DAY4DBG
#undef ENABLE_DAY4DBG
