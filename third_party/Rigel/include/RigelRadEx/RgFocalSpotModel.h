#pragma once
#include <vector>




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FocalSpotModel);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	focal spot(초점 크기) 형상. raylet 노드/가중치 생성 규칙을 결정한다.
		enum class FocalSpotShape
		{
			/// 가우시안 초점 분포. setSpotSizeMm 은 FWHM(mm)로 해석되며 σ=FWHM/2.3548.
			/// raylet 노드/가중치는 Gauss–Hermite 구적으로 생성한다(홀수 N → 중심 raylet 포함).
			Gaussian,
			/// 균일 사각(top-hat) 초점 분포. setSpotSizeMm 은 전폭(mm)로 해석되며
			/// 노드는 등간격 midpoint, 가중치는 1/N 균일.
			UniformRect
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MBIR focal spot(초점 크기) raylet forward model (MBIR Optics Phase 2).
		///
		/// focal spot blur 는 배율 의존(shift-variant, 물체-검출기 거리 비례)이라 검출기면 단일 PSF 로
		/// 접을 수 없다. 물리적으로 올바른 모델은 소스면 샘플링(raylet)이다: 초점 분포를 N×N 그리드로
		/// 이산화해 각 raylet 을 소스 오프셋 (du_r, dv_r) 가 적용된 shifted geometry 로 투영하고,
		/// 투과율 도메인에서 가중 평균한다.
		///
		/// build() 절차:
		///   1. U/V 각 축마다 1D 노드/가중치를 만든다.
		///      - Gaussian : Gauss–Hermite 노드 x_i, 가중치 w_i(Σw=√π). σ=FWHM/2.3548 로
		///        offset = √2·σ·x_i, weight = w_i/√π (Σ=1).
		///      - UniformRect : 전폭 W 를 N 등분한 각 셀의 중심 offset = −W/2 + (i+0.5)·W/N,
		///        weight = 1/N.
		///   2. U/V 텐서곱으로 N×N raylet 을 만든다. weight_r = wU·wV (Σ=1).
		///
		/// @note 크기(mm)는 U(측면, 검출기 u)/V(축방향, 검출기 v) 이방을 허용한다. 소스 오프셋 축·부호는
		///       MBIR 진입 시 shifted geometry 로 SourceOffsetX(+=du)/SourceOffsetY(+=dv) 에 가산된다.
		/// @note N 은 홀수(1,3,5,7,9)만 허용한다 — 짝수 N 은 중심 raylet 이 없어 centerline 근사와
		///       정합이 흐려진다(setGridSize 에서 예외).
		class RIGELRADEX_API FocalSpotModel : public Object
		{
		public:
			using Self = FocalSpotModel;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(FocalSpotModel);
			rgNewMacro(Self);

		public:
			virtual ~FocalSpotModel();

		public:
			/// @brief focal spot 크기 [mm] (이방 허용). Gaussian=FWHM, UniformRect=전폭.
			///        sizeU = 검출기 u(측면), sizeV = 검출기 v(축방향). 음수는 build() 시 예외.
			void setSpotSizeMm(float sizeU, float sizeV);
			/// @brief 초점 형상(기본 Gaussian).
			void setShape(FocalSpotShape shape);
			/// @brief raylet 그리드 크기 N (기본 3, 1=identity). 홀수 1/3/5/7/9 만 허용(그 외 예외).
			void setGridSize(int n);

			/// @brief 모델 준비(축별 노드/가중치 → N×N 텐서곱). 실패 시 예외.
			void build();
			bool isBuilt() const;
			/// @brief N==1 또는 크기≈0(U·V 모두) 퇴화. true 면 MBIR 는 기존 경로를 그대로 쓴다(비트 동일).
			bool isIdentity() const;

		public:
			// --- 진단 getter (build() 이후 유효) ---
			int   rayletCount() const;			///< R = N² (identity 여도 논리적 R; MBIR 는 isIdentity 로 우회)
			int   gridSize() const;				///< N
			FocalSpotShape shape() const;		///< 설정된 형상
			float spotSizeMmU() const;			///< 설정된 sizeU [mm]
			float spotSizeMmV() const;			///< 설정된 sizeV [mm]
			float offsetUmm(int r) const;		///< raylet r 의 소스 U 오프셋 [mm]
			float offsetVmm(int r) const;		///< raylet r 의 소스 V 오프셋 [mm]
			float weight(int r) const;			///< raylet r 의 가중치 (Σ_r weight = 1)

		protected:
			FocalSpotModel();
			FocalSpotModel(const FocalSpotModel&) = delete;
			FocalSpotModel& operator=(const FocalSpotModel&) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
