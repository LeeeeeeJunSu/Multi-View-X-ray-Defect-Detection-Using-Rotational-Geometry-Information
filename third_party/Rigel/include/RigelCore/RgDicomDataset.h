#pragma once
#include "RgDicomTag.h"
#include "RgDicomVR.h"

// Forward declarations
class DcmDataset;

namespace rg
{
	rgPointerDeclaration(DicomDataset);

	/**
	 * @ingroup CoreClass
	 * @brief DICOM 데이터셋의 관리 및 의료 영상 데이터 입출력을 담당하는 클래스입니다.
	 *
	 * DicomDataset 클래스는 DICOM(Digital Imaging and Communications in Medicine) 표준에 따른
	 * 메타데이터 조작과 픽셀 데이터 핸들링을 제공합니다. DCMTK 라이브러리를 래핑하여
	 * 파일 오픈, 저장, 태그 수정(문자열, 정수, 부동소수점 등) 기능을 수행하며,
	 * 특히 CT 재구성 과정에서 필요한 프로젝션 데이터 처리와 볼륨 슬라이스 생성에 최적화되어 있습니다.
	 * * @note 이 클래스는 Pimpl 패턴을 사용하여 내부 구현(DCMTK 종속성)을 은닉하며,
	 * RigelCore의 이미지 객체(BufferedImage)와 DICOM 포맷 간의 가교 역할을 합니다.
	 */
	class RIGELCORE_API DicomDataset : public Object
	{
	public:
		using Self = DicomDataset;

		/// @brief 클래스 이름을 반환하는 매크로 (객체 식별용)
		rgClassNameMacro(DicomDataset);

		/// @brief 인스턴스 생성을 위한 표준 매크로
		rgNewMacro(Self);

		/**
		 * @brief 파일 경로로부터 새로운 DicomDataset 인스턴스를 생성하고 오픈합니다.
		 * @param filename 로드할 DICOM 파일의 전체 경로 (절대/상대 경로 지원).
		 * @return 생성 및 로드가 완료된 DicomDatasetPtr 포인터. 파일이 없거나 형식이 잘못된 경우 내부에서 예외를 발생시킬 수 있습니다.
		 */
		static DicomDatasetPtr New(const String& filename, bool openHeaderOnly = false);

		/**
		 * @brief 기존의 DcmDataset 핸들을 전달받아 클래스 인스턴스를 생성합니다.
		 * @param dataset 외부에서 생성된 DCMTK DcmDataset 객체의 포인터.
		 * @return 제공된 핸들을 래핑한 DicomDatasetPtr 인스턴스.
		 */
		static DicomDatasetPtr New(DcmDataset* dataset);

	public:
		/**
		 * @brief DicomDataset 소멸자. 할당된 리소스와 내부 데이터셋 핸들을 안전하게 해제합니다.
		 */
		virtual ~DicomDataset();

	public:
		/**
		 * @brief 지정된 DICOM 파일을 읽어 들입니다.
		 * @details 헤더 정보를 메모리에 로드하며, 이후 태그 읽기/쓰기가 가능해집니다.
		 * @param filename 읽어올 파일의 경로.
		 * @exception RuntimeError 파일 경로가 비어있거나 파일을 읽을 수 없는 경우 발생합니다.
		 */
		void open(const String& filename);

		/**
		 * @brief [성능 최적화] 지정된 DICOM 파일의 헤더(메타데이터)만 읽어 들입니다.
		 * @details 픽셀 데이터(Pixel Data)와 같이 용량이 큰 태그는 건너뛰어 메모리 사용량을 최소화하고
		 * 로딩 속도를 극대화합니다. Series 파악이나 기하 정보(Geometry) 추출 목적에 적합합니다.
		 * @param filename 읽어올 파일의 경로.
		 * @exception RuntimeError 파일 경로가 비어있거나 파일을 읽을 수 없는 경우 발생합니다.
		 */
		void openHeaderOnly(const String& filename);

		/**
		 * @brief 현재 메모리에 로드된 데이터셋을 지정된 경로로 저장합니다.
		 * @details 기존 파일이 존재할 경우 경고 없이 덮어씁니다.
		 * @param filename 저장할 파일의 전체 경로.
		 */
		void saveAs(const String& filename);

		/**
		 * @brief 데이터셋의 모든 내용을 초기화합니다.
		 * @details 로드된 모든 태그와 픽셀 데이터를 제거하여 빈 상태로 만듭니다.
		 */
		void clear();

		/**
		 * @brief [성능 최적화] 대용량 시리즈 정렬을 위해 픽셀 데이터를 제외한 기하학적 위치 정보만 빠르게 추출합니다.
		 * @details 파일 전체를 파싱하지 않고 헤더의 특정 부분만 읽어 속도를 극대화합니다.
		 * @param filename 위치 정보를 추출할 DICOM 파일 경로.
		 * @return 이미지 방향 벡터와 위치 벡터를 투영하여 계산된 슬라이스의 물리적 위치 값(float).
		 */
		static float getSliceLocationFast(const String& filename);

	public:
		/**
		 * @brief 현재 데이터셋의 픽셀 데이터 형식을 이미지 처리용 ImageFormat으로 변환하여 반환합니다.
		 * @return BitsAllocated, SamplesPerPixel 등의 태그 조합에 따른 포맷(RGB, Short, Int 등).
		 * @exception RuntimeError 지원하지 않는 포맷(예: 비압축 데이터가 아닌 경우 등)일 때 발생합니다.
		 */
		ImageFormat getImageFormat() const;

		/**
		 * @brief DICOM 표준에 정의된 고유 식별자(UID)를 생성합니다.
		 * @param type 생성할 UID의 루트 타입 (Study, Series, Instance 중 선택).
		 * @return 생성된 ISO 8824 표준 규격의 UID 문자열.
		 */
		enum UIDPrefixType {
			UID_ROOT_STUDY,
			UID_ROOT_SERIES,
			UID_ROOT_INSTANCE
		};
		static String generateUID(UIDPrefixType type = UIDPrefixType::UID_ROOT_INSTANCE);

	public:
		/**
		 * @brief 특정 DICOM 태그가 현재 데이터셋에 포함되어 있는지 여부를 확인합니다.
		 * @param tag 확인할 태그 (Group, Element 정보를 포함하는 DicomTag 객체).
		 * @return 태그가 존재하면 true, 그렇지 않으면 false를 반환합니다.
		 */
		bool tagExists(const DicomTag& tag) const;

		/**
		 * @brief 특정 DICOM 태그에 문자열 형태의 값을 설정합니다.
		 * @details 태그가 이미 존재하면 값을 업데이트하고, 없으면 새로 삽입합니다.
		 * @param tag 대상 DICOM 태그.
		 * @param val 설정할 문자열 데이터.
		 */
		void setStringElement(const DicomTag& tag, const String& val);

		/**
		 * @brief 특정 DICOM 태그의 문자열 값을 읽어옵니다.
		 * @param tag 대상 DICOM 태그.
		 * @param defaultVal 태그를 찾을 수 없거나 데이터가 없는 경우 반환할 기본 문자열 (기본값: L"").
		 * @return 검색된 문자열 값 또는 기본값.
		 */
		String getStringElement(const DicomTag& tag, const String& defaultVal = L"") const;

		/**
		 * @brief 다중 값을 가진 태그(Multi-valued Tag)에서 특정 인덱스의 문자열 값을 추출합니다.
		 * @param tag 대상 DICOM 태그.
		 * @param pos 추출할 값의 인덱스 (0부터 시작).
		 * @param defaultVal 인덱스가 범위를 벗어나거나 태그가 없는 경우의 기본값.
		 * @return 지정된 위치의 문자열 값.
		 */
		String getStringElement(const DicomTag& tag, int pos, const String& defaultVal = L"") const;

		/**
		 * @brief 특정 DICOM 태그에 부동 소수점(float) 값을 설정합니다.
		 * @param tag 대상 DICOM 태그.
		 * @param val 설정할 float 값.
		 */
		void setFloatElement(const DicomTag& tag, float val);

		/**
		 * @brief 특정 DICOM 태그에서 부동 소수점(float) 값을 읽어옵니다.
		 * @param tag 대상 DICOM 태그.
		 * @param defaultVal 태그가 없을 경우 반환할 기본값.
		 * @param pos 다중 값인 경우의 인덱스 (기본값: 0).
		 * @return 읽어온 float 값 또는 기본값.
		 */
		float getFloatElement(const DicomTag& tag, float defaultVal, int pos = 0) const;

		/**
		 * @brief 특정 DICOM 태그에 정수(int) 값을 설정합니다.
		 * @param tag 대상 DICOM 태그.
		 * @param val 설정할 정수 데이터.
		 */
		void setIntElement(const DicomTag& tag, int val);

		/**
		 * @brief 특정 DICOM 태그에서 정수(int) 값을 읽어옵니다.
		 * @param tag 대상 DICOM 태그.
		 * @param defaultVal 태그가 없을 경우 반환할 기본값.
		 * @param pos 다중 값인 경우의 인덱스 (기본값: 0).
		 * @return 읽어온 정수 값 또는 기본값.
		 */
		int getIntElement(const DicomTag& tag, int defaultVal, int pos = 0) const;

	public:
		/**
		 * @brief 현재 데이터셋의 픽셀 데이터를 제공된 이미지 버퍼로 복사합니다.
		 * @details 데이터셋의 크기(Columns, Rows) 및 포맷이 이미지 버퍼와 일치해야 합니다.
		 * @param dst 픽셀 데이터를 저장할 목적지 BufferedImage2 객체 포인터.
		 * @exception RuntimeError 이미지 버퍼와 데이터셋의 크기나 포맷이 일치하지 않을 때 발생합니다.
		 */
		void copyPixelsTo(BufferedImage2Ptr dst) const;

		/**
		 * @brief 제공된 이미지 버퍼의 픽셀 데이터를 데이터셋의 PixelData 태그로 복사합니다.
		 * @details 이미지의 크기 및 BitsAllocated 등 관련 메타데이터도 자동으로 업데이트됩니다.
		 * @param src 소스 데이터를 가진 BufferedImage2 객체 포인터.
		 */
		void copyPixelsFrom(BufferedImage2Ptr src);

		/**
		 * @brief 이미지 저장 시 방향 정보(Direction Vector)를 이미지 헤더로부터 가져올지 여부를 설정합니다.
		 * @param val true이면 이미지 객체 내의 기하 정보를 우선 사용, false이면 기본 방향 정보 적용.
		 */
		void setUseDirectionFromImageInfo(bool val);

		/**
		 * @brief 현재 설정된 이미지 헤더 방향 정보 사용 여부를 반환합니다.
		 */
		bool getUseDirectionFromImageInfo() const;

		/**
		 * @brief 내부적으로 사용 중인 DCMTK의 DcmDataset 포인터를 반환합니다.
		 * @details 클래스에서 지원하지 않는 특수한 태그 조작이 필요한 경우 직접 접근에 사용합니다.
		 */
		DcmDataset* getDatasetHandle() const;

	public:
		/**
		 * @brief 픽셀 데이터를 제외한 2D 기하학적 메타데이터(Geometry)만 빠르게 추출합니다.
		 * @details openHeaderOnly()와 연계하여 사용하면, 무거운 픽셀 데이터를 읽어오는 오버헤드 없이
		 * 이미지의 해상도(Size), 시작점(Origin), 픽셀 간격(Spacing), 방향 코사인(Direction Vector) 정보만을
		 * 담은 ImageInfo 객체를 즉시 생성할 수 있습니다. 대용량 시리즈의 기하 정보 일관성을 검증할 때 매우 유용합니다.
		 * @return 2D 기하 정보가 설정된 ImageInfo<2>::Pointer 인스턴스.
		 * @exception RuntimeError 데이터셋이 로드되어 있지 않은 경우 발생합니다.
		 */
		rg::ImageInfo<2>::Pointer getImageInfo2D() const;

		/**
		 * @brief 현재 데이터셋의 메타데이터와 픽셀을 사용하여 새로운 이미지 객체를 생성합니다.
		 * @param type 메모리 타입 (예: RgMemType::CPU, RgMemType::GPU).
		 * @param deviceID 사용할 장치의 ID (기본값: 0).
		 * @return 메타데이터(Origin, Spacing, Direction 등)가 설정된 BufferedImage2Ptr 인스턴스.
		 */
		rg::BufferedImage2Ptr loadImage(RgMemType type, int deviceID = 0) const;

		/**
		 * @brief 특정 데이터 타입(T)으로 템플릿화된 이미지 객체를 로드합니다.
		 * @tparam T 이미지 픽셀의 데이터 타입 (예: float, unsigned short).
		 */
		template <typename T>
		typename rg::Image<T, 2>::Pointer loadImageT(RgMemType type, int deviceID = 0) const
		{
			return std::dynamic_pointer_cast<rg::Image<T, 2>>(loadImage(type, deviceID));
		}

		/**
		 * @brief 제공된 이미지 데이터를 기반으로 단일 2D 프로젝션 영상을 DICOM 파일로 저장합니다.
		 * @details SOP Class UID 등 영상 종류(Modality)에 따른 필수 태그들을 자동으로 설정합니다.
		 * @param filename 저장할 파일 경로.
		 * @param img 저장할 소스 이미지 데이터.
		 */
		void saveImage(const String& filename, BufferedImage2Ptr img);

		/**
		 * @brief 현재 데이터셋 내의 정보를 그대로 DICOM 파일로 저장합니다.
		 * @param filename 저장할 파일 경로.
		 */
		void saveImage(const String& filename);

		/**
		 * @brief 3D 볼륨의 한 슬라이스 정보를 구성하여 DICOM 파일로 저장합니다.
		 * @details Instance Number 및 Image Position/Orientation(Patient) 정보가 volInfo와 인덱스에 따라 계산되어 저장됩니다.
		 * @param filename 저장할 파일 경로.
		 * @param img 슬라이스 이미지 데이터.
		 * @param volInfo 볼륨 전체의 기하학적 메타데이터 정보.
		 * @param globalSliceIdx 볼륨 내에서 해당 슬라이스가 가지는 순차적 인덱스.
		 */
		void saveSlice(const String& filename, BufferedImage2Ptr img, typename ImageInfo<3>::Pointer volInfo, uint globalSliceIdx = 0);

		/**
		 * @brief DICOM 헤더 저장 시 X축 방향 벡터의 부호를 반전시킬지 여부를 확인합니다.
		 */
		bool getFlipHeaderDirectionX() const;

		/**
		 * @brief DICOM 헤더 저장 시 X축 방향 벡터의 부호를 강제로 반전시킵니다.
		 * @note 실제 픽셀 데이터 배열은 유지되며, 메타데이터(Image Orientation Patient) 상의 좌표 체계만 변경됩니다.
		 * @param flip 반전시키려면 true, 유지하려면 false.
		 */
		void setFlipHeaderDirectionX(bool flip);

		/**
		 * @brief DICOM 헤더 저장 시 Y축 방향 벡터의 부호를 반전시킬지 여부를 확인합니다.
		 */
		bool getFlipHeaderDirectionY() const;

		/**
		 * @brief DICOM 헤더 저장 시 Y축 방향 벡터의 부호를 강제로 반전시킵니다.
		 */
		void setFlipHeaderDirectionY(bool flip);

		/**
		 * @brief DICOM 헤더 저장 시 Z축 방향 벡터의 부호를 반전시킬지 여부를 확인합니다.
		 */
		bool getFlipHeaderDirectionZ() const;

		/**
		 * @brief DICOM 헤더 저장 시 Z축 방향 벡터의 부호를 강제로 반전시킵니다.
		 */
		void setFlipHeaderDirectionZ(bool flip);

	private:
		/// @brief 기본 생성자 (상속 및 내부 생성을 위해 은닉)
		DicomDataset();

		/// @brief 외부 데이터셋 핸들을 이용한 생성자 (내부 사용 전용)
		DicomDataset(DcmDataset* dataset);

	private:
		struct impl;
		/// @brief 구현 세부 사항을 은닉하기 위한 독점적 소유권 포인터 (Pimpl)
		std::unique_ptr<impl> m_impl;
	};
}