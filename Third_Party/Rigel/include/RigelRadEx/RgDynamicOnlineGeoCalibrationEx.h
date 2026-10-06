#pragma once
//#include "RigelRadEx/RgDynamicOnlineGeoCalibration.h"


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DynamicOnlineGeoCalibrationExResult);
        /**
         * @ingroup RadClass
		 * @class DynamicOnlineGeoCalibrationExResult
		 * @brief 동적 온라인 보정(Dynamic Online Calibration) 수행 결과를 담는 클래스
		 *
		 * 이 클래스는 @ref DynamicOnlineGeoCalibrationEx::findOptimal() 함수의 실행 결과로 생성되며,
		 * 최적화된 기하학 정보와 부가적인 수행 결과를 제공합니다.
		 *
		 * ### 포함 정보
		 * - 보정 수행 후 계산된 **최적의 기하학 정보** (`ThreeDGeometryPtr`)
		 * - 전체 보정에 소요된 **실행 시간 (초 단위)**
		 * - 보정 수행 결과로 생성된 **전체 투영 행렬 리스트** (`std::vector<double>`)
		 *
		 * 사용자는 이 클래스를 통해 보정된 Geometry를 후속 재구성 파이프라인에 전달하거나,
		 * 내부 연산 시간을 로그로 기록하거나, 보정된 투영 행렬을 외부에 저장할 수 있습니다.
		 *
		 * 본 객체는 사용자가 직접 생성하지 않으며, `DynamicOnlineGeoCalibrationEx` 내부에서만 생성됩니다.
		 *
		 * @note Geometry 및 Projection Matrix 정보는 보정 과정에서 설정한 ROI, 샘플링, 반복 횟수 등에 따라 달라질 수 있습니다.
		 *
		 * @see DynamicOnlineGeoCalibrationEx::findOptimal()
		 * @see DynamicOnlineGeoCalibrationEx
		 */
        class RIGELRADEX_API DynamicOnlineGeoCalibrationExResult : public Object
        {
        public:
            using Self = DynamicOnlineGeoCalibrationExResult;           ///< Self typedef
            rgNewMacro(Self);                                           ///< New 매크로
            rgClassNameMacro(DynamicOnlineGeoCalibrationExResult);     ///< 클래스 이름 매크로
            friend class DynamicOnlineGeoCalibrationEx;

        public:
            /// @brief 소멸자
            virtual ~DynamicOnlineGeoCalibrationExResult();

            /**
             * @brief 보정을 통해 계산된 최적의 3D 기하학 정보를 반환합니다.
             * @return 최적화된 Geometry 객체
             */
            ThreeDGeometryPtr getOptimalGeometry() const;

            /**
             * @brief 보정 수행에 소요된 시간을 반환합니다.
             * @return 보정 수행 시간 (초 단위)
             */
            double getElapsedSeconds() const;

            /**
             * @brief 보정 결과로 계산된 전체 투영 행렬을 반환합니다.
             *
             * 반환되는 행렬은 projection 수만큼의 3×4 행렬들이 일렬로 저장된 벡터이며,
             * 행 우선(row-major) 방식으로 구성되어 있습니다.
             *
             * @return 투영 행렬 리스트 (row-major 3x4 × N개)
             */
            const std::vector<double>& getProjectionMatrices() const;

        protected:
            /**
             * @brief 객체 상태를 출력합니다 (디버깅용)
             */
            void printSelf(std::wostream& os, Indent indent) const override;

        private:
            /// 생성자 (외부에서 직접 생성 불가)
            DynamicOnlineGeoCalibrationExResult();

            struct impl;
            std::unique_ptr<impl> m_impl;
        };


        /**
         * @ingroup RadEnum
         * @enum ProjectionRotationDirectionType
         * @brief 디스크에 저장된 투영 이미지를 읽어올 때 적용할 회전 방향을 정의하는 열거형
         *
         * 이 열거형은 투영 이미지 파일을 디스크에서 로드할 때 이미지의 저장 방향이
         * 시스템 기준과 다를 경우, 올바른 방향으로 정렬하기 위해 사용됩니다.
         *
         * 투영 이미지가 획득 장비 또는 저장 포맷에 따라 시계 방향 또는 반시계 방향으로
         * 90도 회전된 상태로 저장되어 있을 수 있으며, 이러한 경우 해당 회전 방향을 명시적으로 지정하여
         * 읽어들인 이미지가 보정 또는 재구성 알고리즘에 맞게 정렬되도록 합니다.
         *
         * @note 이 설정은 이미지 자체의 내용을 회전하여 해석할지 여부를 지정하는 것이며,
         *       보정 또는 재구성 알고리즘의 회전과는 별개의 동작입니다.
         */
        enum class ProjectionRotationDirectionType {
            None,   /**< 회전 없음. 디스크에 저장된 이미지가 정방향으로 저장되어 있을 때 사용합니다. */
            CW90,   /**< 디스크에 저장된 이미지가 시계 방향으로 90도 회전되어 있을 때 사용합니다. */
            CCW90   /**< 디스크에 저장된 이미지가 반시계 방향으로 90도 회전되어 있을 때 사용합니다. */
        };

		rgPointerDeclaration(DynamicOnlineGeoCalibrationEx);
        /**
         * @ingroup RadClass
         * @class DynamicOnlineGeoCalibrationEx
         * @brief 실시간 동적 투영 기하학 보정 기능을 제공하는 클래스
         *
         * 이 클래스는 스캔 중 발생할 수 있는 기하학적 불일치(예: 기계적 떨림, 회전축 기울어짐, 검출기 변형 등)를
         * 자동으로 보정하여 재구성 정확도를 향상시키는 기능을 제공합니다.
         *
         * 각 투영 이미지별로 개별 기하학 파라미터를 최적화함으로써 정렬 오차를 효과적으로 보정합니다.
         * Global Alignment와는 달리, 각 투영에 대해 별도의 정밀 보정을 수행합니다.
         *
         * ### 핵심 기능
         * - Projection-specific alignment 최적화 수행
         * - 초기 기하학을 기반으로 한 정렬 보정
         * - 각 기하학 파라미터에 대해 보정 범위(불확실성)를 설정 가능
         * - GPU 메모리 사용량과 정확도를 조절할 수 있는 품질 설정 지원
         * - 내부 연산 샘플링 수 설정을 통해 속도/정밀도 조정 가능
         * - ROI 설정을 통한 투영 이미지의 일부분만 보정 대상으로 지정 가능
         *
         * ### 사용 전 요구사항
         * - `setInitialGeometry()`를 통해 **사전 보정된 이상적 Geometry**를 반드시 제공해야 합니다.
         *   이 값은 최적화 시작점으로 사용되므로, 자동 기하학 보정(Auto Geometry Calibration)이나
         *   정밀 측정 장비 등을 통해 추정된 기하학이어야 합니다.
         *
         * - `setProjectionStack()`을 통해 **raw 포맷의 투영 이미지 파일 스택**을 지정해야 합니다.
         *   파일 이름은 `printf` 스타일의 템플릿 문자열로 정의되며, `.raw` 확장자만 지원됩니다.
         *
         * ### 파라미터 튜닝 가이드
         * - **샘플링 수(`setSampling`)**:
         *   연산 중의 보정 정확도를 조절합니다. 일반적으로 500 ~ 50,000 사이의 값을 사용합니다.
         *   값이 클수록 보정 품질은 높아지지만 연산 시간이 길어집니다.
         *
         * - **품질 인자(`setAvailableGPUMemoryInMB`)**:
         *   보정 과정에서 사용하는 GPU 메모리의 양을 조절합니다. 값이 클수록 정확도는 향상되나 자원 사용량이 증가하고 오랜 계산 시간이 요구됩니다.
         *
         * @see findOptimal()
         * @see setInitialGeometry()
         * @see setSampling()
         * @see setProjectionStack()
         */
        class RIGELRADEX_API DynamicOnlineGeoCalibrationEx
        {
        public:
            using Self = DynamicOnlineGeoCalibrationEx;           ///< Self typedef
            rgNewMacro(Self);                                     ///< 객체 생성 매크로
            rgClassNameMacro(DynamicOnlineGeoCalibrationEx);      ///< 클래스 이름 매크로

        public:
            /**
             * @brief 소멸자
             */
            ~DynamicOnlineGeoCalibrationEx();

        public:
            /**
             * @brief 보정기 초기화
             */
            void init();

            /**
             * @brief 내부 상태 초기화 및 자원 해제
             */
            void clear();

            /**
             * @brief 보정기가 초기화되었는지 확인
             * @return 초기화 여부
             */
            bool initialized() const;

        public:
            /**
             * @brief 전체 스캔 플래그를 재설정
             * @param val 설정할 값
             */
            void resetAllScanFlags(bool val);

            /**
			 * @brief 특정 파라미터에 대해 최적화 여부를 설정합니다.
			 *
			 * 이 함수는 지정한 파라미터에 대해 최적화 대상으로 포함할지 여부를 설정합니다.
			 * 단, 다음 파라미터에 대해서만 설정이 가능하며, 그 외의 항목은 무시됩니다:
			 *
			 * - `RayCastParameterType::ProjOffsetX`
			 * - `RayCastParameterType::ProjOffsetY`
			 * - `RayCastParameterType::SID`
			 * - `RayCastParameterType::InplaneRot`
			 * - `RayCastParameterType::OutOfPlaneRot`
			 *
			 * @param id 최적화 대상 파라미터 ID
			 * @param val true로 설정 시 해당 파라미터를 최적화에 포함시킵니다.
			 */
            void setOptimizationFlag(RayCastParameterType id, bool val);

            /**
             * @brief 특정 파라미터가 최적화 대상에 포함되는지 여부를 반환합니다.
             *
             * 유효한 파라미터는 다음과 같습니다:
             *
             * - `ProjOffsetX`, `ProjOffsetY`, `SID`, `InplaneRot`, `OutOfPlaneRot`
             *
             * 그 외 항목에 대해서는 false 또는 내부 기본값이 반환될 수 있습니다.
             *
             * @param id 파라미터 ID
             * @return 최적화 활성화 여부
             */
            bool getOptimizationFlag(RayCastParameterType id) const;

            /**
             * @brief 특정 파라미터의 최적화 범위를 설정합니다.
             *
             * 이 함수는 지정된 파라미터에 대해 보정 시 허용되는 최대 오차 범위를 설정합니다.
             * 단, 아래 항목들에 대해서만 설정이 가능합니다:
             *
             * - `ProjOffsetX`, `ProjOffsetY`, `SID`, `InplaneRot`, `OutOfPlaneRot`
             *
             * 범위 단위는 파라미터 종류에 따라 다릅니다:
             * - 위치 보정 파라미터 (`ProjOffsetX`, `ProjOffsetY`, `SID`) → **mm**
             * - 회전 보정 파라미터 (`InplaneRot`, `OutOfPlaneRot`) → **degree**
             *
             * @param id 최적화 대상 파라미터 ID
             * @param val 최적화 허용 범위
             */
            void setOptimizationRange(RayCastParameterType id, double val);

            /**
             * @brief 특정 파라미터에 대해 설정된 최적화 범위를 반환합니다.
             *
             * 반환 가능한 파라미터는 다음과 같습니다:
             *
             * - `ProjOffsetX`, `ProjOffsetY`, `SID`, `InplaneRot`, `OutOfPlaneRot`
             *
             * 반환값의 단위는 다음과 같습니다:
             * - 위치 보정 파라미터 → **mm**
             * - 회전 보정 파라미터 → **degree**
             *
             * @param id 파라미터 ID
             * @return 설정된 최적화 범위 (단위: mm 또는 degree)
             */
            double getOptimizationRange(RayCastParameterType id) const;

            /**
			 * @brief 투영 이미지 스택을 설정합니다.
			 *
			 * 이 함수는 로컬 디스크의 연속된 raw 파일들로부터 투영 이미지를 읽어와,
			 * 보정 대상이 되는 투영 이미지 스택을 구성합니다.
			 *
			 * 사용자는 다음의 정보를 명시해야 합니다:
			 *
			 * - **projInfo**: 투영 이미지의 해상도, 크기, 원점 위치등을 포함하는 메타데이터 (`ImageInfo<2>`).
			 *   이는 각 raw 파일을 어떻게 해석할지를 정의합니다.
			 *
			 * - **nameTempl**: 투영 이미지 파일 이름의 포맷 문자열 (예: `"proj_%04d.raw"`)
			 *   - `printf` 스타일의 형식을 사용하며, `%d` 자리에 투영 인덱스가 삽입됩니다.
			 *   - 예: `"C:/scan/proj_%03d.raw"` → `"proj_000.raw"`, `"proj_001.raw"`, ...
			 *   - **반드시 확장자가 `.raw`인 파일만 지원**됩니다.
			 *     다른 포맷(tiff, dcm 등)은 허용되지 않습니다.
			 *
			 * - **startIdx**: 처음 읽을 투영 이미지의 인덱스 (기본값: 0)
			 *   해당 인덱스부터 순차적으로 파일을 읽습니다.
			 *
			 * @note 모든 파일은 동일한 크기와 픽셀 형식을 가져야 하며, 이는 `projInfo`에 설정된 값과 일치해야 합니다.
			 * @note 파일 존재 여부나 읽기 실패에 대한 오류는 내부적으로 처리되며, `findOptimal()` 수행 전 반드시 유효성을 점검해야 합니다.
			 *
			 * @param projInfo 투영 이미지에 대한 메타데이터 포인터
			 * @param nameTempl 투영 raw 파일의 이름 템플릿 (printf 스타일)
			 * @param startIdx 투영 파일을 읽기 시작할 인덱스 (기본값: 0)
			 */
            void setProjectionStack(rg::ImageInfo<2>::Pointer projInfo, const String& nameTempl, int startIdx = 0);

            /**
             * @brief 초기 기하학 정보 설정
             *
             * 동적 기하학 보정을 수행하기 위해 기준이 되는 초기 기하학 정보를 설정합니다.
             * 전달되는 기하학 정보는 최적화의 시작점으로 사용되며,
             * 보정 결과의 품질과 수렴 속도에 큰 영향을 미칩니다.
             *
             * 따라서 이 초기 기하학은 사용자가 **이미 사전에 보정(calibrated)된 상태의 Geometry**,
             * 즉 실제 시스템에서 측정된 이상적인 Geometry에 근접한 값을 전달해야 합니다.
             *
             * 예를 들어, 자동 기하학 보정(auto geometry calibration)이나 외부 측정 장비를 통해
             * 미리 추정된 Geometry를 사용하는 것이 바람직합니다.
             *
             * 부정확한 초기 기하학을 입력하면 보정 실패 또는 부정확한 결과로 이어질 수 있습니다.
             *
             * @param val 사전 보정된 초기 기하학 정보 (`ThreeDGeometryPtr`)
             */
            void setInitialGeometry(rg::rad::ThreeDGeometryPtr val);

            /**
             * @brief DynOnlineCalibration 기반 기하학 보정에서 사용되는 샘플링 수를 조회합니다.
             *
             * 이 샘플링 값은 투영 간 정렬 최적화 과정에서의 보정 정확도와 성능을 조절합니다.
             * 값이 클수록 보정의 신뢰도(정확도)는 증가하지만 연산 시간도 증가합니다.
             * 반대로 값이 작을수록 빠른 연산이 가능하지만 보정 품질이 떨어질 수 있습니다.
             *
             * 일반적으로 500 ~ 50,000 범위의 값이 사용되며, 복잡한 기하학 왜곡을 정밀하게 보정하려면
             * 더 높은 값을 사용하는 것이 좋습니다.
             *
             * @return 현재 설정된 샘플링 수 (정밀도 수준)
             */
            size_t getSampling() const;

            /**
             * @brief DynOnlineCalibration 기반 기하학 보정에서 사용할 샘플링 수를 설정합니다.
             *
             * 투영 정렬 최적화의 신뢰도와 연산 성능을 균형 있게 조절하기 위한 매개변수입니다.
             *
             * - 값이 클수록 보정 정확도가 증가하지만 계산 시간이 길어집니다.
             * - 값이 작을수록 계산 속도는 빨라지지만 보정 품질이 낮아질 수 있습니다.
             *
             * @note 일반적으로 500 ~ 50,000 범위가 권장되며, 시스템의 성능과 분석 목적에 따라 조정해야 합니다.
             * @param val 설정할 샘플링 수
             */
            void setSampling(size_t val);

            /**
			  * @brief 기하학 보정 최적화 반복 횟수를 조회합니다.
			  *
			  * 이 값은 보정 알고리즘의 최적화 루프가 몇 회 반복될지를 정의합니다.
			  * 반복 횟수가 많을수록 기하학 정렬의 정밀도가 향상될 수 있지만,
			  * 연산 시간도 길어집니다.
			  *
			  * 대부분의 경우 한 번의 반복만으로도 충분히 개선된 결과를 얻을 수 있으나,
			  * 더 높은 정렬 정확도를 기대할 경우 2~3회의 반복을 설정하기도 합니다.
			  *
			  * @return 현재 설정된 반복 횟수
			  */
            int getNumOfIteration() const;

            /**
             * @brief 기하학 보정 최적화를 위한 반복 횟수를 설정합니다.
             *
             * 이 함수는 투영별 기하학 보정을 수행할 때 사용하는 최적화 반복 횟수를 지정합니다.
             *
             * - 대부분의 경우 1회의 반복만으로도 충분한 품질 향상이 가능하지만,
             * - 더 정밀한 보정을 원하는 경우 2~3회의 반복을 설정하면 도움이 될 수 있습니다.
             * - 반복 횟수가 너무 많을 경우 계산 시간이 길어질 수 있으므로 적절한 균형이 필요합니다.
             *
             * @param val 설정할 반복 횟수 (1 이상의 정수)
             */
            void setNumOfIteration(int val);

            /**
             * @brief 투영 회전 방향 조회
             */
            ProjectionRotationDirectionType getProjectionRotation() const;

            /**
             * @brief 투영 회전 방향 설정
             */
            void setProjectionRotation(ProjectionRotationDirectionType val);

            /**
             * @brief 투영 이미지에 적용할 ROI (좌/상/우/하) Crop 영역을 조회합니다.
             *
             * 동적 온라인 보정(Dynamic Online Calibration) 시 전체 투영 이미지를 사용할 수도 있지만,
             * 특정 영역(예: 노이즈가 많은 가장자리 등)을 제외하고 중심부만을 대상으로 보정하고자 할 경우
             * 이 Crop 설정을 통해 관심 영역(ROI, Region of Interest)을 지정할 수 있습니다.
             *
             * 반환되는 값은 (left, top, right, bottom)의 픽셀 단위 여백이며,
             * 각 방향에서 얼마나 잘라낼지를 지정합니다.
             *
             * @return 현재 설정된 ROI Crop 여백 (픽셀 단위)
             */
            RgVec4i getCropRadius() const;

            /**
             * @brief 투영 이미지에 적용할 ROI (좌/상/우/하) Crop 영역을 설정합니다.
             *
             * 동적 온라인 보정(Dynamic Online Calibration)을 수행할 때,
             * 전체 투영 이미지가 아닌 중심부 등 특정 영역만을 대상으로 보정을 수행하고 싶을 경우
             * 이 함수를 통해 각 방향의 Crop 영역을 지정할 수 있습니다.
             *
             * 예를 들어 (left=20, top=10, right=20, bottom=10)으로 설정하면,
             * 좌우로 각 20픽셀, 상하로 각 10픽셀이 잘려나간 상태로 보정이 수행됩니다.
             *
             * @note Crop을 사용하지 않으려면 (0, 0, 0, 0)으로 설정하면 됩니다.
             *
             * @param roi 좌/상/우/하 방향의 crop 여백을 지정하는 벡터
             */
            void setCropRadius(RgVec4i roi);

            /**
             * @brief 동적 온라인 보정(Dynamic Online Calibration)에서 사용할 GPU 메모리 용량을 조회합니다.
             *
             * 이 값은 보정 알고리즘이 사용할 수 있도록 예약된 GPU 메모리 용량을 의미하며, 단위는 MB입니다.
             * 설정된 메모리 범위 내에서 보정이 수행되며, 실제 사용량은 투영 이미지 해상도에 따라 달라질 수 
             * 있습니다.
             *
             * @return 현재 설정된 GPU 메모리 사용 한계 (MB 단위)
             */
            int getAvailableGPUMemoryInMB() const;

            /**
			  * @brief 동적 온라인 보정(Dynamic Online Calibration)을 위해 사용할 GPU 메모리 용량을 설정합니다.
			  *
			  * 이 함수는 보정 알고리즘이 사용할 수 있는 최대 GPU 메모리 양(MB 단위)을 설정합니다.
			  * 충분한 메모리 설정은 보정 성능을 높이는 데 도움이 되지만,
			  * **너무 많은 메모리를 설정할 경우 오히려 연산 시간 및 전체 수행 시간이 증가할 수 있습니다.**
			  *
			  *
			  * @note 이 값은 시스템 GPU 자원 상황에 맞게 설정되어야 하며,
			  *       권장 최소값은 512~1024MB입니다.
			  *       **무작정 큰 값을 설정하기보다는, 실제 필요한 품질과 해상도에 맞춰 설정하는 것이 바람직합니다.**
			  *
			  * @param val 사용할 GPU 메모리 최대 용량 (MB 단위)
			  */
            void setAvailableGPUMemoryInMB(int val);



        public:
            /**
             * @brief 진행 상황 이벤트 핸들러
             * @return 진행률 이벤트 시그널
             */
            RgSignal<void(const rg::String& step, const float&)>& progressEvent();

        public:
            /**
             * @brief 최적의 기하학 파라미터 탐색 실행
             * @param stopEvent 외부 중지 이벤트 핸들
             * @return 보정 결과 객체
             */
            DynamicOnlineGeoCalibrationExResultPtr findOptimal(Win32Event& stopEvent);

        protected:
            /**
             * @brief 생성자 (protected)
             */
            DynamicOnlineGeoCalibrationEx();

        private:
            struct impl;
            std::unique_ptr<impl> m_impl; ///< 구현체 (Pimpl idiom)
        };
	}
}


