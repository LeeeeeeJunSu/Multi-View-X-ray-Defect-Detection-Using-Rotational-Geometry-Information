#pragma once


namespace rg
{
	namespace rad
	{
		template <uint Dim>
		struct Rotation
		{
			float Angle[Dim];
		};

		template <>
		struct Rotation<2>
		{
			float Angle[1];
		};

		template <>
		struct Rotation<3>
		{
			float Angle[3];
		};
	}
}

