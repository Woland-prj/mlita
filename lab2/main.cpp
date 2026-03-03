#include "IO.h"
#include "RingFinding.h"
#include <iostream>

int main()
{
	IO io{};
	const int m = io.ReadInt();
	const int n = io.ReadInt();

	std::vector<std::string> roomGrid;

	try
	{
		roomGrid = io.ReadGrid(m, n);
	} catch (const std::exception& ex)
	{
		std::cerr << "ERROR: " << ex.what() << std::endl;
		return 1;
	}

	if (const auto safeMoveTime = ring_finding::CountRotationTime(roomGrid); safeMoveTime == ring_finding::notime)
		io.Write("No");
	else
		io.Write(safeMoveTime);

	return 0;
}