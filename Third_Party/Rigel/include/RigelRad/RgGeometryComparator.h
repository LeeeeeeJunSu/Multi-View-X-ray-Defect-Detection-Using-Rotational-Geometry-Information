#pragma once
#include "RgProjectionGeometry.hpp"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(GeometryComparator);

		/**
		 * @ingroup RadClass
		 * @brief 단일 가상 점이 두 기하학 정보에 의해 검출기 평면에 투영된 2D 좌표 쌍과 그 거리를 저장하는 구조체입니다.
		 * @details 주로 검출기 평면의 벡터 필드(Quiver plot) 시각화를 위해 사용되며, 오차가 어느 방향으로 발생했는지 직관적으로 보여줍니다.
		 */
		struct ProjectedPointPair {
			RgPoint2f refPoint;    ///< 기준 기하학에 의해 투영된 2D 픽셀 좌표
			RgPoint2f targetPoint; ///< 비교 대상 기하학에 의해 투영된 2D 픽셀 좌표
			float distance;        ///< 두 투영 점 사이의 픽셀 단위 유클리디안 거리 (오차)
		};

		/**
		 * @ingroup RadClass
		 * @brief 두 개의 투영 기하학 데이터를 비교하여 산출된 기하학적 오차(Mismatch) 분석 결과를 담는 구조체입니다.
		 */
		struct GeometryMismatchResult
		{
			// 1. 기존 지표 (대시보드 및 라인 차트용)
			/**
			 * @brief 전체 투영 영상에 걸친 평균 기하학적 오차 수치입니다.
			 * @details 값이 0에 가까울수록 두 기하학 데이터가 완벽하게 일치함을 의미합니다.
			 */
			double overallMismatch = 0.0;

			/**
			 * @brief 투영 인덱스별로 산출된 평균 오차 리스트입니다.
			 * @details 투영 각도에 따라 오차가 어떻게 변동하는지(예: 일정한 오차, 특정 구간에서의 오차 급증 등)를 보여주는 라인 차트에 활용됩니다.
			 */
			std::vector<double> perProjectionMismatchList;

			// 2. [추가] 3D 가상 객체 민감도 시각화용
			/**
			 * @brief 특정 3D 가상 점이 360도 전체 투영 동안 발생시킨 평균 오차입니다.
			 * @details 3D 뷰어에서 캘리브레이션 오차에 민감하게 반응하는 물리적 위치를 색상으로 렌더링할 때 사용됩니다.
			 */
			std::vector<double> perVirtualPointMismatchList;

			// 3. [추가] 검출기 평면 벡터 필드 시각화용
			/**
			 * @brief 투영 뷰어에서 벡터 필드 시각화에 사용되는 상세 데이터입니다.
			 * @details 외부 배열 인덱스는 프로젝션 순서, 내부 배열 인덱스는 가상 점의 순서를 의미합니다.
			 */
			std::vector<std::vector<ProjectedPointPair>> perProjectionPointPairs;

			// 4. 최적화 파라미터 정보
			/**
			 * @brief 팬텀 설치 위치의 미세한 차이로 인한 전체적인 위치 오차가 소프트웨어적으로 보정되었는지 여부입니다.
			 */
			bool isPositionCorrected = false;

			/**
			 * @brief 위치 보정이 적용되었을 때 내부적으로 추정된 3D 회전 변환 행렬입니다.
			 */
			RgMatrix3x3f estimatedRotationParams;

			/**
			 * @brief 위치 보정이 적용되었을 때 내부적으로 추정된 3D 평행 이동 벡터입니다.
			 */
			RgVec3f estimatedTranslationParams;
		};

		/**
		 * @ingroup RadClass
		 * @brief 다수의 기하학 데이터를 교차 비교하여 장비의 기계적 일관성(재현성)을 평가한 결과를 담는 구조체입니다.
		 */
		struct SystemReproducibilityResult
		{
			/**
			 * @brief 장비가 여러 번의 스캔에서 얼마나 일관된 궤적을 유지하는지 나타내는 전체 시스템 재현성 점수입니다.
			 */
			double overallReproducibilityScore = 0.0;

			/**
			 * @brief 교차 비교가 수행된 기하학 데이터의 인덱스 쌍 목록 (예: 1회차 vs 2회차).
			 */
			std::vector<std::pair<size_t, size_t>> comparedPairs;

			/**
			 * @brief 각 쌍에 대해 수행된 세부적인 기하학적 오차 산출 결과 목록입니다.
			 */
			std::vector<GeometryMismatchResult> pairWiseResults;
		};







		/**
		 * @ingroup RadClass
		 * @brief C-arm CT 장비의 기하학적 정렬 불량 정도를 객관적인 수치로 평가하는 비교 도구 클래스입니다.
		 * @details 가상의 3D 점들을 이용하여 시스템 사양에 종속되지 않는 독립적인 오차 평가 기준을 제공합니다.
		 */
		class RIGELRAD_API GeometryComparator
		{
		public:
			using Self = GeometryComparator;
			using Pointer = std::shared_ptr<Self>;
			using ProjectionGeometryPtr = ProjectionGeometry<3>::Pointer;
			rgNewMacro(Self);

		public:
			virtual ~GeometryComparator() = default;

		public:
			/**
			 * @brief 오차 측정 시뮬레이션에 사용될 3D 가상 점들의 목록을 설정합니다.
			 */
			void setVirtualPointList(const std::vector<RgPoint3f>& virtualPointList) { m_virtualPointList = virtualPointList; }

			/**
			 * @brief 캘리브레이션 팬텀의 물리적 설치 위치가 달라서 발생하는 단순 좌표계 오차를 계산 과정에서 무시할지 여부를 설정합니다.
			 * @details 이 기능을 활성화하면, 장비 자체의 순수한 기계적 오차만을 더 정확하게 측정할 수 있습니다.
			 */
			void setPhantomPositionCorrectionEnabled(bool enabled) { m_phantomPositionCorrectionEnabled = enabled; }

			/**
			 * @brief 팬텀 위치 보정 기능의 활성화 상태를 반환합니다.
			 */
			bool isPhantomPositionCorrectionEnabled() const { return m_phantomPositionCorrectionEnabled; }

		public:
			/**
			 * @brief 두 개의 투영 기하학 데이터를 비교하여 장비의 정렬 오차 정도를 수치화합니다.
			 * @param geometry1 기준이 되는 투영 기하학 정보
			 * @param geometry2 비교 대상이 되는 투영 기하학 정보
			 * @return 평균 오차 수치 및 시각화를 위한 세부 데이터가 포함된 결과 객체
			 */
			GeometryMismatchResult computeMismatch(const ProjectionGeometryPtr geometry1, const ProjectionGeometryPtr geometry2) const;

			/**
			 * @brief 여러 회차의 캘리브레이션 데이터를 상호 비교하여, 장비의 구동 재현성(안정성)을 종합적으로 측정합니다.
			 * @param geometryList 캘리브레이션을 통해 얻어진 다수의 투영 기하학 정보 리스트
			 * @return 시스템 전체의 평균 재현성 점수와 개별 비교 쌍의 세부 결과가 포함된 객체
			 */
			SystemReproducibilityResult computeSystemReproducibility(const std::vector<ProjectionGeometryPtr>& geometryList) const;

		private:
			GeometryComparator();

		private:
			std::vector<RgPoint3f> m_virtualPointList;
			bool m_phantomPositionCorrectionEnabled;
		};





		// ------------------------------------------------------------------------------
		//							결과 출력 연산자 정의 
		// ------------------------------------------------------------------------------

		// 1. ProjectedPointPair 템플릿 출력 연산자
		template<typename CharT, typename Traits>
		inline std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, const ProjectedPointPair& p)
		{
			// RgPoint2f 내부 원소 접근 방식이 [0], [1] 이라고 가정
			os << os.widen('{') << os.widen(' ') << "Ref: (" << p.refPoint[0] << ", " << p.refPoint[1] << "), "
				<< "Target: (" << p.targetPoint[0] << ", " << p.targetPoint[1] << "), "
				<< "Dist: " << p.distance << os.widen(' ') << os.widen('}');
			return os;
		}

		// 2. GeometryMismatchResult 템플릿 출력 연산자
		template<typename CharT, typename Traits>
		inline std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, const GeometryMismatchResult& res)
		{
			os << "GeometryMismatchResult {\n";
			os << "  Overall Mismatch : " << std::fixed << std::setprecision(6) << res.overallMismatch << "\n";

			os << "  Per-Projection   : [" << res.perProjectionMismatchList.size() << " items]\n";
			os << "  Per-Virtual-Point: [" << res.perVirtualPointMismatchList.size() << " items]\n";

			size_t projCount = res.perProjectionPointPairs.size();
			size_t pointCount = projCount > 0 ? res.perProjectionPointPairs[0].size() : 0;
			os << "  Point Pairs Data : [" << projCount << " x " << pointCount << "]\n";

			os << "  Position Corrected: " << (res.isPositionCorrected ? "True" : "False") << "\n";

			if (res.isPositionCorrected)
			{
				os << "  [Rotation Matrix]\n";
				for (int r = 0; r < 3; ++r)
				{
					os << "    | "
						<< std::setw(10) << res.estimatedRotationParams(r, 0) << ", "
						<< std::setw(10) << res.estimatedRotationParams(r, 1) << ", "
						<< std::setw(10) << res.estimatedRotationParams(r, 2) << " |\n";
				}

				os << "  [Translation Vector]\n"
					<< "    ( "
					<< res.estimatedTranslationParams[0] << ", "
					<< res.estimatedTranslationParams[1] << ", "
					<< res.estimatedTranslationParams[2] << " )\n";
			}
			os << "}";
			return os;
		}

		// 3. SystemReproducibilityResult 템플릿 출력 연산자
		template<typename CharT, typename Traits>
		inline std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, const SystemReproducibilityResult& sysRes)
		{
			os << "SystemReproducibilityResult {\n";
			os << "  Overall Score: " << std::fixed << std::setprecision(6) << sysRes.overallReproducibilityScore << "\n";
			os << "  Compared Pairs: " << sysRes.comparedPairs.size() << "\n";

			for (size_t i = 0; i < sysRes.comparedPairs.size(); ++i)
			{
				os << "    Pair <" << sysRes.comparedPairs[i].first << ", " << sysRes.comparedPairs[i].second << "> "
					<< "-> Mismatch: " << sysRes.pairWiseResults[i].overallMismatch << "\n";
			}
			os << "}";
			return os;
		}
	}
}