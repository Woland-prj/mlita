#include "Beds.h"

#include <format>

Beds::Beds(const int rows, const int cols)
	: m_rows(rows)
	, m_cols(cols)
{
}

void Beds::ReadField(const std::vector<std::string>& strGrid)
{
	if (strGrid.size() != m_rows)
		throw std::invalid_argument(
			std::format("Field size is not equal to M %d", m_rows));
	size_t i = 0;
	for (const auto& str : strGrid)
	{
		if (str.length() != m_cols)
			throw std::invalid_argument(
				std::format("String length of \"%s\" is not equal to N %d", str, m_cols));
		std::ranges::copy(str, m_field[i++].begin());
	}
}

int Beds::Solve()
{
	m_longestPath = 0;
	for (int i = 0; i < m_rows; i++)
	{
		for (int j = 0; j < m_cols; j++)
		{
			if (m_field[i][j] != '#')
				continue;

			m_used[i][j] = true;
			Dfs(i, j, 1);
			m_used[i][j] = false;
		}
	}
	return m_longestPath;
}

void Beds::Dfs(const int i, const int j, const int current)
{
	m_longestPath = std::max(m_longestPath, current);
	NeighborList neighbors = GetNeighbors(i, j);

	for (size_t k = 0; k < neighbors.size; ++k)
	{
		auto [ni, nj] = neighbors.data[k];
		m_used[ni][nj] = true;
		Dfs(ni, nj, current + 1);
		m_used[ni][nj] = false;
	}
}

Beds::NeighborList Beds::GetNeighbors(const int i, const int j) const
{
	NeighborList result{};

	for (auto [di, dj] : kDirs)
	{
		int ni = i + di;
		int nj = j + dj;

		if (ni < 0 || ni >= m_rows || nj < 0 || nj >= m_cols)
			continue;

		if (m_field[ni][nj] != '#' || m_used[ni][nj])
			continue;

		result.data[result.size++] = { ni, nj };
	}

	return result;
}