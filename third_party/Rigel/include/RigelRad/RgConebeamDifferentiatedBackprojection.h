#pragma once
#include "RgThreeDGeometry.h"


namespace rg
{
	class Stream;

	namespace rad
	{
		/// @ingroup RadEnum
		/// @brief 원형 cone-beam differentiated backprojection의 적분 방식을 지정합니다.
		enum class ConebeamDBPMode
		{
			Standard, ///< Yu 등의 식 (17)에 따른 PI-line 구간 DBP
			Weighted  ///< Yu 등의 식 (23)에 따른 full-scan weighted DBP (omega0=1/2)
		};

		/// @ingroup RadClass
		/// @brief 원형 cone-beam projection stack을 x 방향 PI-line DBP volume으로 변환합니다.
		///
		/// 각 output (y,z) line은 theta=0 chord와 대응하고, chord의 양의 방향은 output의
		/// world +x 방향입니다. Rigel detector의 +U와 논문 좌표 u의 부호 차이는 내부에서
		/// 변환합니다. Standard mode는 식 (17), Weighted mode는 full-scan 식 (23)을 사용합니다.
		///
		/// 이 클래스는 360도 원형 scan만 지원합니다. short scan, offset/tilted detector,
		/// helical scan은 지원하지 않습니다.
		///
		/// @code{.cpp}
		/// void runDBP(rg::Image<float, 3>* projections,
		///     rg::rad::ThreeDGeometry* geometry, rg::Image<float, 3>* dbp,
		///     rg::Image<float, 2>* constants, rg::Image<uchar, 2>* valid)
		/// {
		///     rg::rad::ConebeamDifferentiatedBackprojection::execute(
		///         projections, geometry, dbp, constants, valid,
		///         rg::rad::ConebeamDBPMode::Standard);
		/// }
		/// @endcode
		class RIGELRAD_API ConebeamDifferentiatedBackprojection
		{
		public:
			/// @brief Standard 또는 Weighted DBP와 PI-line 적분 상수를 계산합니다.
			/// @param projectionStack attenuation projection stack ({Nu,Nv,Nview})
			/// @param geometry projection stack과 같은 순서의 원형 3-D geometry
			/// @param dbpVolume 출력 DBP volume ({Nx,Ny,Nz})
			/// @param lineIntegralMap 출력 PI-line 적분 상수 map ({Ny,Nz}, index-only)
			/// @param validLineMask 출력 유효 line mask ({Ny,Nz}, 값은 0 또는 1)
			/// @param mode Standard 또는 Weighted 적분 방식
			/// @param stream GPU 실행 stream. Host image에서는 무시됩니다.
			///
			/// @details 모든 image extent는 0보다 커야 합니다. 출력 세 개는 입력 projection과
			/// 동일한 memory type을 사용하고 GPU image는 모두 같은 device에 있어야 합니다.
			/// @p dbpVolume 의 x축은 양의 spacing과 world +x 방향을 사용해야 합니다.
			/// Projection U spacing은 양수이고 U index축은 physical +U 방향이어야 하며, detector
			/// 중심 index는 physical (0,0)에 대응해야 합니다. V index축의 부호 반전은 허용하지만
			/// projection metadata의 in-plane 회전이나 detector offset 표현은 지원하지 않습니다.
			///
			/// @throws rg::Exception null pointer, 크기, memory type, device 또는 geometry 조건이
			/// 올바르지 않을 때 발생합니다.
			static void execute(
				Image<float, 3>* projectionStack,
				ThreeDGeometry* geometry,
				Image<float, 3>* dbpVolume,
				Image<float, 2>* lineIntegralMap,
				Image<uchar, 2>* validLineMask,
				ConebeamDBPMode mode,
				Stream* stream = nullptr);
		};
	}
}
