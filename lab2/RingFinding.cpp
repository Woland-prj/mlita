#include "RingFinding.h"

#include <iostream>
#include <queue>

using Position = std::pair<int, int>;

std::ostream& operator<<(std::ostream& out, const Position& pos)
{
	out << "row: " << pos.first << " col: " << pos.second << "\n";
	return out;
}

static constexpr size_t k_safeOccupiedPositionsCount = 4;

static constexpr Position k_safeStartPos = { 0, 0 };
static constexpr std::array<Position, k_safeOccupiedPositionsCount> k_safeOccupiedPositions = {
	{ k_safeStartPos, { 0, 1 }, { 1, 0 }, { 1, 1 } },
};
static constexpr std::array<Position, 4> k_dirs = {
	{ { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 } },
};

static constexpr char k_chairChar = '@';
static constexpr char k_freeCellChar = '.';
static constexpr char k_safeChar = '#';
static constexpr char k_unmoveFurnitureChar = '*';

static constexpr int k_safeMoveCost = 60;

bool isBlocked(const std::vector<std::string>& grid, const Position pos)
{
	auto [row, col] = pos;
	if (row < 0 || row >= grid.size() || col < 0 || col >= grid[0].size())
		return true;
	if (grid[row][col] == '*')
		return true;
	return false;
}

bool isInSafeZone(const Position& pos)
{
	for (const auto& safePos : k_safeOccupiedPositions)
		if (safePos == pos)
			return true;
	return false;
}

int BfsForChair(
	const std::vector<std::string>& grid,
	const Position& start,
	Position& finish)
{
	const int rows = grid.size();
	const int cols = grid[0].size();

	std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, ring_finding::notime));
	std::queue<Position> q;

	q.push(start);
	dist[start.first][start.second] = 0;

	while (!q.empty())
	{
		auto [r, c] = q.front();
		q.pop();

		for (auto [dr, dc] : k_dirs)
		{
			int nr = r + dr;
			int nc = c + dc;

			if (nr < 0 || nr >= rows || nc < 0 || nc >= cols)
				continue;

			if (dist[nr][nc] != ring_finding::notime)
				continue;

			const char cell = grid[nr][nc];

			if (cell == k_unmoveFurnitureChar || cell == k_safeChar)
				continue;

			if (isInSafeZone({nr, nc}) && Position{nr, nc} != start)
				continue;

			dist[nr][nc] = dist[r][c] + 1;

			if (cell == k_freeCellChar)
			{
				finish = {nr, nc};
				return dist[nr][nc];
			}

			q.emplace(nr, nc);
		}
	}

	return ring_finding::notime;
}

int ring_finding::CountRotationTime(std::vector<std::string> roomGrid)
{
	std::vector<Position> chairs;

	for (int r = 0; r < 2; ++r)
		for (int c = 0; c < 2; ++c)
		{
			if (roomGrid[r][c] == k_unmoveFurnitureChar)
				return notime;

			if (!(r == 0 && c == 0) && roomGrid[r][c] == k_chairChar)
				chairs.emplace_back(r, c);
		}

	int totalTime = 0;

	for (const auto chairPos : chairs)
	{
		Position finish;
		const int chairMoveTime = BfsForChair(roomGrid, chairPos, finish);

		if (chairMoveTime == notime)
			return notime;

		totalTime += chairMoveTime;

		roomGrid[chairPos.first][chairPos.second] = k_freeCellChar;
		roomGrid[finish.first][finish.second] = k_chairChar;
	}

	return totalTime + k_safeMoveCost;
}