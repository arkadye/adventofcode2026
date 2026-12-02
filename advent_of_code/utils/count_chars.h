#pragma once

#include <map>
#include <concepts>
#include <iostream>
#include <numeric>

namespace utils
{
	template <typename ValueType, std::integral CountType>
	std::map<ValueType, CountType> count_instances(std::istream& input)
	{
		using ResultType = std::map<ValueType, CountType>;
		auto fold = [](ResultType totals, const ValueType& vt)
		{
			++totals[std::move(vt)];
			return totals;
		};

		using ISS = std::istream_iterator<ValueType>;

		return std::accumulate(ISS{ input }, ISS{}, ResultType{}, fold);
	}
}