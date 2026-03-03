#include "IO.h"
#include <stdexcept>
#include <format>

IO::IO()
		: m_inFile(fopen("INPUT.TXT", "rb"))
		, m_outFile(fopen("OUTPUT.TXT", "wb"))
{
	if (!m_inFile)
	{
		fclose(m_outFile);
		throw std::runtime_error("problems on file loading INPUT.TXT");
	}
	if (!m_outFile)
	{
		fclose(m_inFile);
		throw std::runtime_error("problems on file loading OUTPUT.TXT");
	}
}

IO::~IO() noexcept
{
	// Flush output buffer
	if (m_outPos > 0)
		fwrite(m_outBuf, 1, m_outPos, m_outFile);
	fclose(m_inFile);
	fclose(m_outFile);
}

std::string IO::ReadGridRow(const size_t n)
{
	std::string s;
	s.reserve(n);
	while (s.size() < n)
	{
		const int c = ReadChar();
		if (c == EOF)
			break;
		if (!isspace(static_cast<unsigned char>(c)))
			s.push_back(static_cast<char>(c));
	}
	return s;
}

std::vector<std::string> IO::ReadGrid(size_t m, size_t n)
{
	std::vector<std::string> grid;
	grid.reserve(m);
	for (size_t i = 0; i < m; ++i)
	{
		auto row = ReadGridRow(n);
		if (row.empty())
			break;
		if (row.size() < n)
			throw std::invalid_argument(std::format("Incomplete row: {}", row));
		grid.emplace_back(std::move(row));
	}
	if (grid.size() < m)
		throw std::invalid_argument(std::format("Incomplete grid. Lower than {}", m));
	return grid;
}

std::string IO::ReadLine()
{
	std::string s;
	int c;
	while ((c = ReadChar()) != EOF && c != '\n' && c != '\r')
		s.push_back(static_cast<char>(c));
	return s;
}

void IO::Write(const std::string& s)
{
	for (const char c : s)
		WriteChar(c);
}

void IO::WriteLn(const std::string& s)
{
	Write(s);
	WriteChar('\n');
}

void IO::WriteLn()
{
	WriteChar('\n');
}