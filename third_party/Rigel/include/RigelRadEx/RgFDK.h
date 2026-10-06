#pragma once
#include "RgRecon.h"





namespace rg
{
	namespace rad
	{
		struct SMARTParameter;
		struct FDKParameter;

		/**
		 * @ingroup RadClass
		 * @class FDK
		 * @brief Feldkamp-Davis-Kress(FDK) 알고리즘을 구현한 재구성 클래스입니다.
		 *
		 * FDK 클래스는 CT 재구성의 대표적인 알고리즘인 Feldkamp-Davis-Kress(FDK) 방법을 구현합니다.
		 * 이 클래스는 주파수 도메인에서 필터링을 수행하며, 다양한 필터 유형과 설정을 통해
		 * 결과 영상의 품질과 특성을 조정할 수 있습니다. 또한, 다양한 스캔 모드(Circular, Short, Offset, Local)
		 * 및 아티팩트 감소 옵션을 지원합니다.
		 *
		 * 주요 기능:
		 * - FDK 가중치 설정 및 조회
		 * - 램프 필터 유형 및 차단 주파수 설정
		 * - 단축 스캔(Short Scan), 오프셋 스캔(Offset Scan), 지역 스캔(Local Scan) 지원
		 * - SMART 기반 Streak/Metal 아티팩트 감소 설정
		 * - Force Positivity 옵션
		 * - Truncation Correction
		 *
		 * @tparam T 재구성 데이터의 타입
		 */
		template <typename T>
		class RIGELRADEX_API FDK : public Recon<T>
		{
		public:
			using Self = FDK;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(FDK);
			rgNewMacro(Self);

		public:
			/**
			 * @brief 소멸자
			 */
			virtual ~FDK();

		public:
			/**
			 * @brief FDK 가중치를 설정합니다.
			 *
			 * 이 함수는 FDK 과정에서 일반적으로 사용되는 Cosine Weighting을 설정합니다.
			 * Cosine Weighting은 투영 데이터를 정규화하여 재구성 과정에서 왜곡을 줄이고
			 * 더 정확한 결과를 얻을 수 있도록 도와줍니다.
			 *
			 * @param val True: 가중치 활성화, False: 가중치 비활성화
			 */
			void setFDKWeighting(bool val);

			/**
			 * @brief 현재 FDK 가중치 활성화 여부를 반환합니다.
			 *
			 * FDK 과정에서 Cosine Weighting이 활성화되어 있는지 확인합니다. 이 옵션은
			 * 재구성 과정에서 투영 데이터를 정규화하여 결과의 품질을 개선하는 데 사용됩니다.
			 *
			 * @return True: 활성화, False: 비활성화
			 */
			bool getFDKWeighting() const;

			/**
			 * @brief 램프 필터 유형을 설정합니다.
			 *
			 * FDK 알고리즘에서 필터링은 주파수 도메인에서 수행되며, 다양한 램프 필터 유형을 선택할 수 있습니다.
			 * 이 필터는 재구성 볼륨의 주파수 응답을 조정하여 결과 영상의 품질과 선명도에 영향을 미칩니다.
			 *
			 * @param val 설정할 램프 필터 유형
			 */
			void setRampFilterType(rg::rad::RampFilterType val);

			/**
			 * @brief 현재 설정된 램프 필터 유형을 반환합니다.
			 * @return 램프 필터 유형
			 */
			rg::rad::RampFilterType getRampFilterType() const;

			/**
			 * @brief 램프 필터 차단 주파수를 설정합니다.
			 *
			 * 주파수 도메인에서 고주파 성분을 필터링하기 위해 차단 주파수를 설정합니다.
			 * 기본값은 1이며, 0에 가까울수록 더 많은 고주파 성분이 제거됩니다. 이 설정을 통해
			 * 계산 시간의 증가 없이 효율적으로 고주파 차단 필터를 구현할 수 있습니다.
			 *
			 * @param val 차단 주파수 값
			 */
			void setRampFilterCutoffFrequency(float val);

			/**
			 * @brief 현재 설정된 램프 필터 차단 주파수를 반환합니다.
			 *
			 * 현재 설정된 차단 주파수를 반환하며, 이 값은 주파수 도메인에서 고주파 성분 필터링에 사용됩니다.
			 * 차단 주파수 설정은 효율적인 고주파 차단 필터링을 가능하게 하며, 계산 시간에 영향을 주지 않습니다.
			 *
			 * @return 램프 필터 차단 주파수 값
			 */
			float getRampFilterCutoffFrequency() const;

			/**
			 * @brief 단축 스캔 옵션을 설정합니다.
			 *
			 * 360도 스캔이 아닌 최소 각도(180도 + Fan angle) 만큼 회전하여 촬영하는 경우
			 * 이 옵션을 활성화합니다. 단축 스캔은 데이터 수집 시간을 단축하고 방사선량을 줄이는 데
			 * 유용하지만, 제한된 투영 데이터로 인해 추가적인 보정이 필요하며, 이 옵션을 통해서 보정이 수행됩니다.
			 *
			 * @param val True: 활성화, False: 비활성화
			 */
			void setShortScan(bool val);

			/**
			 * @brief 단축 스캔 활성화 여부를 반환합니다.
			 *
			 * 현재 단축 스캔 옵션이 활성화되어 있는지 확인합니다. 단축 스캔은
			 * 360도 회전 대신 최소 각도(180도 + Fan angle)만큼 회전하여 데이터 수집 시간을 단축하고
			 * 방사선량을 줄이는 데 사용됩니다. 활성화된 경우, 추가적인 보정을 통해 제한된 투영 데이터로도
			 * 정확한 재구성을 수행할 수 있습니다.
			 *
			 * @return True: 활성화, False: 비활성화
			 */
			bool getShortScan() const;

			/**
			 * @brief 오프셋 스캔 옵션을 설정합니다.
			 *
			 * Detector 중심을 이동하여 FOV(Field of View)를 확장한 촬영을 진행한 경우,
			 * 이 옵션을 활성화하여 보정을 수행합니다. 오프셋 스캔은 더 넓은 영역을
			 * 재구성할 수 있도록 도와주며, 정확한 결과를 얻기 위해 필수적인 설정입니다.
			 *
			 * @param val True: 활성화, False: 비활성화
			 */
			void setOffsetScan(bool val);

			/**
			 * @brief 오프셋 스캔 활성화 여부를 반환합니다.
			 *
			 * Detector 중심을 이동하여 FOV(Field of View)를 확장한 경우, 오프셋 스캔 보정이
			 * 활성화되어 있는지 확인합니다. 이 설정은 넓어진 FOV에 대한 정확한 재구성을
			 * 지원합니다.
			 *
			 * @return True: 활성화, False: 비활성화
			 */
			bool getOffsetScan() const;

			/**
			 * @brief 지역 스캔 옵션을 설정합니다.
			 *
			 * 지역 스캔(Local Scan) 옵션은 촬영 대상이 투영 이미지의 좌우 방향으로
			 * 완전히 포함되지 않을 때 발생하는 Truncation Artifact를 방지하기 위한 설정입니다.
			 * 이러한 왜곡은 재구성 결과의 외부 영역이 불완전하게 표현되거나 하얗게 뜨는 현상을 초래합니다.
			 * Local Scan을 활성화하면, 이러한 왜곡을 줄이고 더욱 정확한 재구성 결과를 얻을 수 있습니다.
			 *
			 * @param val True: 활성화, False: 비활성화
			 */
			void setLocalScan(bool val);

			/**
			 * @brief 지역 스캔 활성화 여부를 반환합니다.
			 *
			 * 지역 스캔(Local Scan) 옵션의 활성화 상태를 확인합니다. 이 옵션이 활성화되면
			 * Truncation Artifact를 방지하기 위한 보정이 적용되어, 재구성 결과의 왜곡을 최소화합니다.
			 * 이를 통해 촬영 대상이 투영 이미지에 완전히 포함되지 않은 경우에도
			 * 높은 품질의 재구성을 수행할 수 있습니다.
			 *
			 * @return True: 활성화, False: 비활성화
			 */
			bool getLocalScan() const;

			/**
			 * @brief Force Positivity 옵션을 활성화합니다.
			 *
			 * Force Positivity는 재구성 결과에서 음수 값을 제거하고 모든 값을 양수로 제한합니다.
			 * 이를 통해 물리적 의미를 갖지 않는 음수 값을 억제하고, 결과 볼륨의 품질을 향상시킵니다.
			 * 이 옵션은 특히 데이터의 신뢰성과 정확성을 유지해야 하는 경우에 유용합니다.
			 *
			 * @param val True: 활성화, False: 비활성화
			 */
			void setForcePositivity(bool val);

			/**
			 * @brief Force Positivity 활성화 여부를 반환합니다.
			 *
			 * Force Positivity 설정 상태를 반환합니다. 활성화된 경우, 재구성 결과의 모든 음수 값이 제거되고
			 * 양수로 제한됩니다. 이는 결과의 물리적 타당성을 유지하는 데 도움을 줍니다.
			 *
			 * @return True: 활성화, False: 비활성화
			 */
			bool getForcePositivity() const;

			/**
			 * @brief SMART(Streak & Metal Artifact Reduction Technique) 파라미터를 설정합니다.
			 *
			 * Materials(필수)의 Role 구성으로 BHC(EBHC/MdBHC)와 MAR(LIMAR/NMAR)을 하나의
			 * 오케스트레이션으로 수행합니다. SAR/MAR 보정은 이 SMART 경로로만 제공됩니다.
			 * 비클러스터(단일 볼륨) 재구성에만 적용됩니다.
			 *
			 * @param val SMART 파라미터
			 */
			void setSmartParam(const SMARTParameter& val);

			/**
			 * @brief 현재 설정된 SMART 파라미터를 반환합니다.
			 * @return SMART 파라미터
			 */
			const SMARTParameter& getSmartParam() const;

			/**
			 * @brief 재구성 설정 파라미터(가중치/스캔모드/램프필터/트렁케이션 등)를 일괄 설정/조회합니다.
			 *        I/O(projection/geometry/volume)는 포함하지 않으며, 개별 setter 와 병행 사용 가능합니다.
			 */
			void setFdkParameter(const FDKParameter& val);
			FDKParameter getFdkParameter() const;





			void setNonlinearBackprojectionParam(const NonLinearBackprojectionParam& val);

			const NonLinearBackprojectionParam& getNonlinearBackprojectionParam() const;



			/**
			 * @brief 백프로젝션 알고리즘을 설정합니다.
			 *
			 * CT 재구성에서 사용될 백프로젝션 알고리즘을 설정합니다.
			 * 이 알고리즘은 투영 데이터를 역투영하여 볼륨 이미지를 생성하는 데 사용됩니다.
			 *
			 * @param algorithm 설정할 백프로젝션 알고리즘
			 */
			void setBackprojectionAlgorithm(const BackprojectionAlgorithmConstants& algorithm);

			/**
			 * @brief 현재 설정된 백프로젝션 알고리즘을 반환합니다.
			 *
			 * 현재 재구성 과정에서 사용 중인 백프로젝션 알고리즘을 반환합니다.
			 *
			 * @return 백프로젝션 알고리즘 상수
			 */
			BackprojectionAlgorithmConstants getBackprojectionAlgorithm() const;

			/**
			 * @brief 진행 상황 콜백을 등록합니다.
			 *
			 * 재구성 과정에서 진행 상황을 실시간으로 알리기 위한 콜백을 등록합니다.
			 * 이 함수는 Deprecated 상태이며, 차기 버전에서 제거될 예정입니다.
			 * 새로운 진행 상황 알림 기능은 상위 클래스인 Recon 클래스의
			 * `RgSignal<void(RgImage2f*)>& getInformProgressImageEvent()` 함수로 대체되었습니다.
			 *
			 * @param callback 진행 상황을 알릴 콜백 함수 객체
			 */
			void registerProgressImageCallback(IFDKProgressCallback<T>* callback);

			/**
			 * @brief Truncation 보정 계수를 설정합니다.
			 *
			 * 투영 이미지의 Truncation 아티팩트를 보정하기 위한 계수를 설정합니다.
			 * 이 값은 보정 강도를 제어하며, 적절한 설정을 통해 왜곡을 최소화할 수 있습니다.
			 *
			 * @param val Truncation 보정 계수
			 */
			void setTruncationCorrectionFactor(float val);

			/**
			 * @brief 현재 설정된 Truncation 보정 계수를 반환합니다.
			 *
			 * 현재 Truncation 아티팩트를 보정하는 데 사용되는 계수를 반환합니다.
			 *
			 * @return Truncation 보정 계수
			 */
			float getTruncationCorrectionFactor() const;

			/**
			 * @brief 출력 투영 이미지를 설정합니다.
			 *
			 * 재구성 과정에서 사용될 출력 투영 이미지를 설정합니다.
			 *
			 * @param val 설정할 출력 투영 이미지 객체
			 */
			void setOutputProjection(typename rg::Image<T, 3>::Pointer val);


			bool getShowExtraFOV() const;
			void setShowExtraFOV(bool v);
			

			/**
			 * @brief 현재 설정된 출력 투영 이미지를 반환합니다.
			 *
			 * 현재 설정된 출력 투영 이미지를 반환합니다.
			 * 이 이미지는 재구성 과정의 출력으로 사용됩니다.
			 *
			 * @return 설정된 출력 투영 이미지 객체
			 */
			typename rg::Image<T, 3>::Pointer getOutputProjection() const;



		protected:
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			FDK();
			FDK(const FDK& rhs) = delete;
			FDK& operator=(const FDK& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



	}
}
