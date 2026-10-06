#pragma once


namespace rg
{
	template <uint Dim>
	struct Run
	{
		using IndexType = rg::Index<int, Dim>;
		IndexType coord;
		int len;
		
		_DEV_HOST_DEVICE_ Run() : len(0) {}

		_DEV_HOST_DEVICE_ Run(const IndexType& p, int len) : coord(p), len(len) {}

		_DEV_HOST_DEVICE_ Run(const Run& rhs) :len(rhs.len), coord(rhs.coord) {}

		_DEV_HOST_DEVICE_ Run& operator=(const Run& rhs) {
			len = rhs.len;
			coord = rhs.coord;
			return *this;
		}

		_DEV_HOST_DEVICE_ int x1() const { return coord[0]; }

		_DEV_HOST_DEVICE_ int x2() const { return coord[0] + len - 1; }

#ifndef __SUPPORT_GPU__
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("Index", coord));
			archive(rgMakeNvp2("Length", len));
		}
#endif
	};

	template <uint Dim> _DEV_HOST_DEVICE_ bool operator==(const Run<Dim>& lhs, const Run<Dim>& rhs) { return (lhs.len == rhs.len && lhs.coord == rhs.coord); }
	template <uint Dim> _DEV_HOST_DEVICE_ bool operator!=(const Run<Dim>& lhs, const Run<Dim>& rhs) { return (lhs.len != rhs.len || lhs.coord != rhs.coord); }


	template <uint Dim>
	inline std::ostream & operator<<(std::ostream & os, const rg::Run<Dim> & val)
	{
		os << val.coord << "/ " << val.len;
		return os;
	}

	template <uint Dim>
	inline std::wostream & operator<<(std::wostream & os, const rg::Run<Dim> & val)
	{
		os << val.coord << L"/ " << val.len;
		return os;
	}
}

