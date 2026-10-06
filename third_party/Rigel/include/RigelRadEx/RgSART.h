#pragma once
#include "RigelRadEx/RgRecon.h"




namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @tparam	T	재구성 픽셀 타입 (float 만 지원. RgHalf 는 분모 near-0 정밀도 리스크로 미지원)
		///
		/// @brief	SART — Ordered-Subset Simultaneous Algebraic Reconstruction Technique. 멀티GPU/멀티패스를 지원한다.
		///
		/// 대수적(algebraic) 반복 재구성기이다. 통계 우도를 최적화하는 @ref SIR (곱셈형 OS-EM) / @ref MBIR
		/// (가산형 OS-SPS) 와 달리, 가중 최소제곱(weighted least-square) 관점에서 @f$ Ax=b @f$ 를 푸는
		/// ordered-subset 블록 반복법(Wang & Jiang 2002, 식18 — 2형 OS-SART)이다.
		///
		/// @note 클래스명은 곱셈형 OS-EM 을 @ref SIR 로 부르는 관례를 따라 ordered-subset 판(OS-SART)을 그냥
		///       `SART` 로 둔다.
		///
		/// 갱신식(비음수 제약 [·]+, subset @f$ B_{[n]} @f$):
		/// @f[ x_j \leftarrow \Big[\, x_j + \lambda_n \sum_{i\in B_{[n]}} \frac{a_{ij}}{\sum_{i'\in B_{[n]}} a_{i'j}}
		///     \cdot \frac{b_i - A^i x}{a_{i+}} \,\Big]_+ @f]
		/// - @f$ a_{i+} @f$ = ray-box 교차 길이 L (검출기 화소별 정규화, 기하학만 의존 → 1회 precompute)
		/// - 분모 @f$ \sum_{i'\in B_{[n]}} a_{i'j} @f$ = subset 열합 = @f$ B[1] @f$ (backprojection of ones, subset 단위)
		/// - @f$ \lambda_n @f$ = 완화(relaxation) 계수. penalty 강도가 아니다.
		///
		/// 볼륨이 수십 GB(VRAM 상주 불가)여도 SART 특유의 view 별 볼륨 왕복 없이, subset 단위 갱신을 멀티패스
		/// z-slab 스트리밍으로 amortize 한다.
		///
		/// @par 사용 예 (감쇠 소스 + HU 출력)
		/// @code
		/// auto sart = SART<float>::New();
		/// sart->setComputationDevices(devs);
		/// sart->setProjectionSource(attenuationSource);   // 또는 Raw/Transmission
		/// sart->setVolumeSink(huVolumeSink);              // 또는 AttenuationVolumeSink
		/// sart->setGeometry(geometry);
		/// sart->setNumberOfIteration(10);
		/// sart->setNumberOfSubset(10);                    // subset 당 투영 수 >= 2 권장(2형 안정 조건)
		/// sart->setLambda(1.0f);                          // 완화계수 lambda0 (0, 2]
		/// sart->setDelta(0.0f);                           // 완화 감쇠 delta (lambda_n = lambda0 / (1 + delta*iter))
		/// sart->execute(stopEvent);
		/// @endcode
		///
		/// @sa SIR, MBIR, RawProjectionSource, TransmissionProjectionSource, AttenuationProjectionSource, HUVolumeSink, AttenuationVolumeSink
		template <typename T>
		class RIGELRADEX_API SART : public Recon<T>
		{
		public:
			using Self = SART;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(SART);
			rgNewMacro(Self);

		public:
			virtual ~SART();

		public:
			/// @brief	전체 반복 횟수(iteration). 각 iteration 은 모든 subset 을 1회씩 처리한다.
			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);	///< @copydoc getNumberOfIteration

			/// @brief	Ordered subset 개수. 클수록 iteration 당 수렴이 빠르나 잔여 아티팩트가 늘 수 있다.
			///			subset 당 투영 수가 1 이 되면 2형 OS-SART 가 발산할 수 있으므로 >= 2 를 권장한다.
			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);		///< @copydoc getNumberOfSubset

			/// projector 선택 (기본 ExactRayDriven=Siddon + PixelDriven BP)
			rg::rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;
			void	setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);
			/// matched(전치) BP 옵션 (기본 false, FP=DistanceDriven 에서만 유효)
			bool	getMatchedBackprojectionEnabled() const;
			void	setMatchedBackprojectionEnabled(bool val);

			/// @brief	완화(relaxation) 계수 lambda0. **(0, 2] 범위**로 노출되며 범위 밖 값은 clamp 된다. 기본 1.0.
			///
			/// MBIR/SIR 의 lambda(정규화 강도)와 달리 여기서는 **갱신 스텝의 완화 계수**다.
			/// 실제 적용값은 @f$ \lambda_n = \lambda_0 / (1 + \delta\,\text{iter}) @f$ 로 iteration 마다 감쇠한다.
			float	getLambda() const;
			void 	setLambda(float val);			///< @copydoc getLambda

			/// @brief	완화 감쇠 계수 delta (>= 0). 기본 0(= 상수 완화).
			///
			/// @f$ \lambda_n = \lambda_0 / (1 + \delta\,\text{iter}) @f$. 비일관(noisy/inconsistent) 데이터에서
			/// 수렴을 안정화하려면 작은 양수(예: 0.5)를 준다. 0 이면 매 iteration lambda0 를 그대로 쓴다.
			float	getDelta() const;
			void	setDelta(float val);			///< @copydoc getDelta

			/// @brief	초기 볼륨을 FDK 재구성으로 warm-start 할지 여부. 기본 false(균일값 0.01 로 시작).
			///
			/// true 로 두면 반복 시작 전에 FDK 로 초기 볼륨을 만들어 수렴을 가속한다.
			bool getInitializeWithFDK() const;
			void setInitializeWithFDK(bool val);	///< @copydoc getInitializeWithFDK

		protected:
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			SART();
			SART(const SART& rhs) = delete;
			SART& operator=(const SART& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



	}
}
