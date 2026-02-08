#include "IO.h"
#include "Beds.h"
#include <iostream>

int main()
{
	IO io{};

	const int m = io.ReadInt();
	const int n = io.ReadInt();

	if (m < 1 || n > 5)
	{
		std::cerr << "Incorrect params: "
				  << "m = " << m << "n = " << n
				  << ". m, n must be >= 1 and <= 5" << std::endl;
		return 1;
	}

	std::vector<std::string> field;
	field.reserve(m);
	for (size_t i = 0; i < m; i++)
		field.push_back(io.ReadGridRow(n));

	Beds solver(m, n);

	solver.ReadField(field);

	io.Write(solver.Solve());
	io.WriteLn();
}