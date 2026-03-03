#ifndef FILEREADER_H
#define FILEREADER_H

#include <cctype>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

class IO
{
public:
	IO();

	~IO() noexcept;

	// Read as int32
	int ReadInt() { return ReadInteger<int>(); }

	// Read as int64
	int64_t ReadLong() { return ReadInteger<int64_t>(); }

	// Read n chars as grid row ignored spaces
	std::string ReadGridRow(size_t n);

	// Read n chars as grid with m row, n cols
	// throws std::invalid_argument, if grid is incomplete
	std::vector<std::string> ReadGrid(size_t m, size_t n);

	// Read entire line (for mixed-format inputs)
	std::string ReadLine();

	// Write signed integer
	void Write(const int x) { WriteInteger(x); }

	// Write signed long
	void Write(const int64_t x) { WriteInteger(x); }

	// Write string
	void Write(const std::string& s);

	// Write line with newline
	void WriteLn(const std::string& s);

	// Write newline char '\n'
	void WriteLn();

private:
	static constexpr size_t BUFFER_SIZE = 1 << 20; // 1 mb buffer

	// Low-level buffered character read
	int ReadChar()
	{
		if (m_inPos >= m_inEnd)
		{
			m_inEnd = fread(m_inBuf, 1, BUFFER_SIZE, m_inFile);
			m_inPos = 0;
			if (m_inEnd == 0)
				return EOF;
		}
		return static_cast<unsigned char>(m_inBuf[m_inPos++]);
	}

	// Low-level buffered character write
	void WriteChar(const char c)
	{
		if (m_outPos >= BUFFER_SIZE)
		{
			fwrite(m_outBuf, 1, BUFFER_SIZE, m_outFile);
			m_outPos = 0;
		}
		m_outBuf[m_outPos++] = c;
	}

	template <typename T>
	T ReadInteger()
	{
		static_assert(std::is_signed_v<T>, "ReadInteger supports signed types only");
		T x = 0;
		int c;
		bool neg = false;

		do
		{
			c = ReadChar();
			if (c == EOF)
				return 0;
		} while (c != '-' && !isdigit(static_cast<unsigned char>(c)));

		if (c == '-')
		{
			neg = true;
			c = ReadChar();
		}

		while (isdigit(static_cast<unsigned char>(c)))
		{
			x = x * 10 + (c - '0');
			c = ReadChar();
		}

		return neg ? -x : x;
	}

	template <typename T>
	void WriteInteger(T x)
	{
		char buf[32];
		int len = 0;
		unsigned long long v;

		if (x < 0)
		{
			WriteChar('-');
			v = -static_cast<long long>(x);
		}
		else
			v = x;

		do
		{
			buf[len++] = static_cast<char>('0' + v % 10);
			v /= 10;
		} while (v > 0);

		while (len--)
			WriteChar(buf[len]);
	}

	FILE* m_inFile;
	FILE* m_outFile;
	char m_inBuf[BUFFER_SIZE]{};
	char m_outBuf[BUFFER_SIZE]{};
	size_t m_inPos = 0, m_inEnd = 0;
	size_t m_outPos = 0;
};

#endif // FILEREADER_H
