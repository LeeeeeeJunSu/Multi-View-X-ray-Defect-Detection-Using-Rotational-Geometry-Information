#pragma once
#include "RigelCore/RgImage.h"


namespace rg
{
	class Stream;

	namespace rad
	{
		/// @ingroup RadClass
		/// @brief 유한 구간 Hilbert 역변환으로 DBP volume을 복원합니다.
		///
		/// 필터 방향은 volume의 world +x 방향이며, 각 (y,z) line의 전체 x extent를
		/// support로 사용합니다. @c validLineMask 가 0인 line은 output을 0으로 만듭니다.
		/// Standard DBP와 Weighted DBP가 동일한 필터를 공유합니다.
		///
		/// @code{.cpp}
		/// void invertDBP(rg::Image<float, 3>* dbp,
		///     rg::Image<float, 2>* constants, rg::Image<uchar, 2>* valid,
		///     rg::Image<float, 3>* output)
		/// {
		///     rg::rad::FiniteHilbertFilter::execute(dbp, constants, valid, output);
		/// }
		/// @endcode
		class RIGELRAD_API FiniteHilbertFilter
		{
		public:
			/// @brief Yu 등의 식 (13)에 따른 finite Hilbert inversion을 수행합니다.
			/// @param dbpVolume 입력 DBP volume ({Nx,Ny,Nz})
			/// @param lineIntegralMap PI-line 적분 상수 map ({Ny,Nz}, index-only)
			/// @param validLineMask 유효 line mask ({Ny,Nz}, 값은 0 또는 1)
			/// @param outputVolume 출력 volume ({Nx,Ny,Nz})
			/// @param stream GPU 실행 stream. Host image에서는 무시됩니다.
			///
			/// @details @p dbpVolume 과 @p outputVolume 은 크기와 물리 정보를 공유하고 x spacing이
			/// 양수이며 x축이 world +x 방향이어야 합니다. 네 image는 같은 memory type을 사용하고,
			/// GPU image는 같은 device에 있어야 합니다. DBP와 output은 동일하거나 겹치는 storage를
			/// 사용할 수 없습니다.
			///
			/// @throws rg::Exception null pointer, 크기, physical information, memory type, device,
			/// storage overlap 조건이 올바르지 않을 때 발생합니다.
			static void execute(
				Image<float, 3>* dbpVolume,
				Image<float, 2>* lineIntegralMap,
				Image<uchar, 2>* validLineMask,
				Image<float, 3>* outputVolume,
				Stream* stream = nullptr);
		};
	}
}
