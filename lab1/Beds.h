#ifndef BEDS_H
#define BEDS_H
#include <array>
#include <vector>

class Beds
{
public:
	Beds(int rows, int cols);
	~Beds() = default;

	void ReadField(const std::vector<std::string>& strGrid);
	int Solve();

private:
	static constexpr int MAX_EDGE_SIZE = 5;
	static constexpr std::array<std::pair<int, int>, 4> kDirs{
	        {{1, 0}, {-1, 0}, {0, 1}, {0, -1}}
	};

	struct NeighborList
	{
		std::array<std::pair<int, int>, 4> data;
		size_t size = 0;
	};

	void Dfs(int i, int j, int current);
	[[nodiscard]] NeighborList GetNeighbors(int i, int j) const;

	int m_rows{};
	int m_cols{};

	std::array<std::array<char, MAX_EDGE_SIZE>, MAX_EDGE_SIZE> m_field{};
	std::array<std::array<bool, MAX_EDGE_SIZE>, MAX_EDGE_SIZE> m_used{};

	int m_longestPath = 0;
};

#endif //BEDS_H
