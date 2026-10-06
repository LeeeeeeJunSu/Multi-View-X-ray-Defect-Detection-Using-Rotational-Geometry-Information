///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgTextBuffer.h

#pragma once


namespace rg
{
	rgPointerDeclaration(TextBuffer);

	class RIGELCORE_API TextBuffer
	{
	public:
		using Self = TextBuffer;
		using Pointer = std::shared_ptr<Self>;
		static Pointer New() { return Pointer(new Self()); }
		static Pointer New(const wchar_t * buffer, std::size_t size) { return Pointer(new Self(buffer, size)); }
		static Pointer New(const std::wstring & text) { return Pointer(new Self(text)); }
		static Pointer New(std::wistream & stream, size_t ioBlockSize = 1024) { return Pointer(new Self(stream, ioBlockSize)); }

	public:
		TextBuffer();
		TextBuffer(const wchar_t * buffer, std::size_t size);
		TextBuffer(const std::wstring & text);
		TextBuffer(std::wistream & stream, size_t ioBlockSize = 1024);

		void set(const wchar_t * _buffer, std::size_t _size);
		void set(const std::wstring & text);
		bool set(std::wistream & stream, size_t ioBlockSize = 1024);
		void append(const std::wstring& _buffer);
		void append(const wchar_t * _buffer, std::size_t _size);
		bool writeTo(std::wostream & stream) const;

		void clear();

		void allocate(std::size_t _size);

		wchar_t * getData();
		const wchar_t * getData() const;
		wchar_t * getBinaryBuffer();
		const wchar_t * getBinaryBuffer() const;

		std::wstring getText() const;
		operator std::wstring() const;  // cast to string, to use a buffer as a string
		TextBuffer & operator=(const std::wstring & text);

		long size() const;

		std::wstring getNextLine();
		std::wstring getFirstLine();
		bool isLastLine();
		void resetLineReader();

		friend std::wostream & operator<<(std::wostream & ostr, const TextBuffer & buf);
		friend std::wistream & operator >> (std::wistream & istr, TextBuffer & buf);

		std::vector<wchar_t>::iterator begin();
		std::vector<wchar_t>::iterator end();
		std::vector<wchar_t>::const_iterator begin() const;
		std::vector<wchar_t>::const_iterator end() const;
		std::vector<wchar_t>::reverse_iterator rbegin();
		std::vector<wchar_t>::reverse_iterator rend();
		std::vector<wchar_t>::const_reverse_iterator rbegin() const;
		std::vector<wchar_t>::const_reverse_iterator rend() const;

		struct RIGELCORE_API Line : public std::iterator<std::forward_iterator_tag, Line>
		{
			Line(std::vector<wchar_t>::iterator _begin, std::vector<wchar_t>::iterator _end);
			const std::wstring & operator*() const;
			const std::wstring * operator->() const;
			const std::wstring & asString() const;
			Line& operator++();
			Line operator++(int);
			bool operator!=(Line const& rhs) const;
			bool operator==(Line const& rhs) const;
			bool empty() const;

		private:
			std::wstring line;
			std::vector<wchar_t>::iterator _current, _begin, _end;
		};

		struct RIGELCORE_API Lines {
			Lines(std::vector<wchar_t> & buffer);
			Line begin();
			Line end();

		private:
			std::vector<wchar_t>::iterator _begin, _end;
		};

		Lines getLines();

	private:
		std::vector<wchar_t>	buffer;
		Line			currentLine;
	};


	//--------------------------------------------------
	RIGELCORE_API TextBuffer rgBufferFromFile(const String & path, bool binary = false);

	//--------------------------------------------------
	RIGELCORE_API bool rgBufferToFile(const String & path, TextBuffer & buffer, bool binary = false);
	
}

