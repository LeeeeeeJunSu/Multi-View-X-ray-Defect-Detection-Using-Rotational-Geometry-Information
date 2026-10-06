#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRadEx/RgIVolumeSink.h"
#include "RigelRadEx/RgIProjectionSource.h"
#include "RgFilterObject.h"


namespace internals
{
	template <typename T>
	struct  ReconParam;
}

namespace rg
{
	namespace rad
	{	
		class ReconReportImpl;
		class RIGELRADEX_API ReconReport : public Object
		{
		public:
			using Self = ReconReport;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ReconReport);

		public:
			ReconReport();
			virtual ~ReconReport();

		protected:
			virtual void printSelf(std::wostream& os, Indent indent) const;

		public:
			ReconReportImpl* m_impl;
		};
		using ReconReportPtr = ReconReport::Pointer;


		/**
		 * @ingroup RadClass
		 * @class Recon
		 * @brief CT 재구성을 위한 모든 객체들의 최상위 클래스로, 공통적인 기능을 제공합니다.
		 *
		 * Recon 클래스는 FDK(Feldkamp-Davis-Kress) 및 반복적 재구성 등 다양한 재구성 기법의
		 * 최상위 클래스 역할을 하며, 모든 재구성 과정에서 필요한 기본 기능을 정의합니다.
		 * 주요 기능은 다음과 같습니다:
		 * - 투영 데이터를 입력(ProjectionSource)으로 받아 볼륨 데이터를 출력(VolumeSink)으로 생성
		 * - GPU 계산을 위한 장치 객체 관리
		 * - 최종 재구성 결과에 FOV(Field of View) 마스킹 적용
		 *
		 * 이러한 공통 기능을 제공함으로써 다양한 재구성 알고리즘에서 효율적인 코드 재사용을 가능하게 합니다.
		 *
		 * @tparam T 재구성 데이터의 타입
		 */
		template <typename T>
		class RIGELRADEX_API Recon : public FilterObject
		{
		public:
			using Self = Recon;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(Recon);

		public:
			/**
			 * @brief GPU 계산을 위한 장치를 설정합니다.
			 * @param val 설정할 장치 객체
			 */
			void setComputationDevices(ComputationDevicesPtr val) override;

			/**
			 * @brief 재구성에 사용할 기하학적 정보를 설정합니다.
			 *
			 * FDK 재구성과 같은 경우 다중 볼륨 재구성을 지원하며, 선택적으로 각 볼륨에
			 * 서로 다른 Geometry를 설정할 수 있습니다. 이를 위해 여러 Geometry를 설정하고
			 * 관리하기 위한 함수가 제공됩니다.
			 *
			 * ROI를 설정할 때, 여기에서 설정된 Geometry ID가 함께 지정되어야 하며,
			 * 기본적으로는 0번 Geometry가 사용됩니다.
			 *
			 * @param val 설정할 ThreeDGeometry 객체
			 */
			void setGeometry(rg::rad::ThreeDGeometry* val);

			/**
			 * @brief 현재 설정된 기하학적 정보를 반환합니다.
			 *
			 * 재구성 과정에서 사용되는 Geometry 객체를 반환합니다. 다중 볼륨 재구성을
			 * 지원하며, 각 Geometry는 개별적인 설정을 가질 수 있습니다.
			 *
			 * @return 설정된 ThreeDGeometry 객체
			 */
			rg::rad::ThreeDGeometry* getGeometry() const;

			/**
			 * @brief 여러 기하학적 정보를 설정합니다.
			 *
			 * 다중 볼륨 재구성을 위해 여러 Geometry를 설정할 수 있습니다. 이 함수는
			 * 각 볼륨에 대해 개별 Geometry를 적용할 수 있도록 설계되었습니다.
			 *
			 * @param val 설정할 ThreeDGeometry 객체 리스트
			 */
			void setGeometryList(const std::vector<ThreeDGeometry*>& val);

			/**
			 * @brief 설정된 기하학적 정보 리스트를 반환합니다.
			 *
			 * 현재 설정된 Geometry 객체 리스트를 반환합니다. 다중 볼륨 재구성을 위해
			 * 각기 다른 Geometry를 사용할 경우 유용합니다.
			 *
			 * @return 설정된 ThreeDGeometry 객체 리스트
			 */
			const std::vector<rg::rad::ThreeDGeometry*>& getGeometryList() const;

			/**
			 * @brief 출력 볼륨 데이터를 설정합니다.
			 *
			 * IVolumeSink<T> 객체는 CT 재구성 파이프라인의 마지막 필터로, 다양한 타입의 볼륨 데이터
			 * (예: HU, Attenuation 등)를 처리하기 위한 최상위 객체입니다. 이 객체는 재구성 결과를
			 * 적절한 형식으로 출력하며, 다양한 출력 요구 사항을 충족할 수 있도록 설계되었습니다.
			 *
			 * @param val 설정할 VolumeSink 객체
			 */
			void setVolumeSink(typename IVolumeSink<T>::Pointer val);

			/**
			 * @brief 현재 설정된 출력 볼륨 데이터를 반환합니다.
			 *
			 * 설정된 IVolumeSink<T> 객체를 반환합니다. 이 객체는 CT 재구성 결과를 저장하거나
			 * 후처리할 수 있는 구조를 제공합니다. 다양한 타입의 볼륨 데이터(HU, Attenuation 등)를
			 * 유연하게 지원합니다.
			 *
			 * @return 설정된 VolumeSink 객체
			 */
			typename IVolumeSink<T>::Pointer getVolumeSink() const;

			/**
			 * @brief 투영 데이터를 설정합니다.
			 *
			 * ProjectionSource 객체는 재구성 파이프라인의 입력 필터로, 투영 데이터를 공급하기 위해 사용됩니다.
			 * 이 객체는 다양한 타입의 투영 데이터(Raw, Transmission, Attenuation 등)를 처리할 수 있는
			 * 추상 객체인 IProjectionSource<T>를 기반으로 구현됩니다. 이를 통해 다양한 데이터 형식을
			 * 유연하게 지원합니다.
			 *
			 * @param val 설정할 ProjectionSource 객체
			 */
			void setProjectionSource(typename IProjectionSource<T>::Pointer val);

			/**
			 * @brief 현재 설정된 투영 데이터를 반환합니다.
			 *
			 * 설정된 ProjectionSource 객체를 반환합니다. ProjectionSource는 투영 데이터 공급을 위한
			 * 파이프라인 입력 필터로 사용되며, IProjectionSource<T>를 기반으로 구현된 다양한 구체 객체를
			 * 사용할 수 있습니다.
			 *
			 * @return 설정된 ProjectionSource 객체
			 */
			typename IProjectionSource<T>::Pointer getProjectionSource() const;

			/**
			 * @brief FOV 마스킹을 활성화 또는 비활성화합니다.
			 *
			 * Circular Orbit Scan을 수행하는 경우 CT 재구성 결과 볼륨은 원기둥 형태의 FOV를 가지며,
			 * 그 외부 영역은 정확한 CT 넘버를 가지기 어렵습니다. 이 함수는 이러한 외부 영역을
			 * 마스킹할 것인지 여부를 설정합니다. 활성화하면 외부 영역이 마스킹되어, 재구성 결과의
			 * 품질과 신뢰도를 개선할 수 있습니다.
			 *
			 * @param val true: 활성화, false: 비활성화
			 */
			void setRoundMask(bool val);

			/**
			 * @brief FOV 마스킹 활성화 여부를 반환합니다.
			 *
			 * Circular Orbit Scan에서 외부 영역을 마스킹할지 여부를 반환합니다. 활성화된 경우,
			 * 재구성 볼륨의 원기둥 외부 영역이 마스킹됩니다.
			 *
			 * @return FOV 마스킹 활성화 여부
			 */
			bool getRoundMask() const;

			/**
			 * @brief 진행 상황을 알리기 위한 이벤트를 반환합니다.
			 *
			 * 재구성 과정에서 설정된 슬라이스 영상을 주기적으로 사용자에게 알리기 위한 이벤트를 제공합니다.
			 * 이 이벤트를 통해 재구성 진행 상황을 시각적으로 확인할 수 있습니다.
			 *
			 * @return 진행 상황 알림 이벤트
			 */
			RgSignal<void(RgImage2f*)>& getInformProgressImageEvent();

			/**
			 * @brief 재구성을 실행합니다.
			 * @param stopEvent 재구성을 중단할 이벤트
			 */
			void execute(Win32Event& stopEvent) override;

			/**
			 * @brief 현재 재구성 보고서를 반환합니다.
			 *
			 * 이 함수는 재구성 결과 정보를 담고 있는 보고서를 반환합니다. 보고서에는 재구성을 수행하는 데
			 * 소요된 시간, 다중 패스 재구성의 경우 패스의 수와 같은 다양한 정보가 포함됩니다.
			 * 이를 통해 재구성 과정 및 결과를 상세히 분석하고 평가할 수 있습니다.
			 *
			 * @return 재구성 보고서 포인터
			 */
			ReconReportPtr getReport() const { return m_reports; }

		protected:
			Recon();
			virtual ~Recon();
			void setParam(::internals::ReconParam<T>* val);

		protected:
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent) = 0;

		protected:
			::internals::ReconParam<T>* m_rp;
			ReconReportPtr m_reports;
			RgSignal<void(RgImage2f*)> m_imageProgressEvent;
		};

	}
}