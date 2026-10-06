#pragma once
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgTime.h"

namespace rg
{
	rgPointerDeclaration(DicomDataset);
	rgPointerDeclaration(DicomSeries);

	/**
	 * @ingroup CoreClass
	 * @brief DICOM 시리즈(Series) 수준의 데이터를 관리하고 볼륨 I/O를 담당하는 클래스입니다.
	 *
	 * DicomSeries 클래스는 동일한 Series Instance UID를 공유하는 파일들의 집합을 관리합니다.
	 * 환자 정보(Patient), 검사 정보(Study), 시리즈 정보(Series) 등의 메타데이터를 유지하며,
	 * 여러 장의 2D 슬라이스를 하나의 3D 볼륨(Volume) 데이터로 로드하거나 저장하는 핵심 기능을 제공합니다.
	 * * @note CT 재구성 알고리즘에 입력될 이미지 시퀀스의 순서를 보장하기 위한 정렬(Sorting) 기능을 포함하며,
	 * RigelCore의 BufferedImage(2D/3D) 객체와 직접적으로 연동됩니다.
	 */
	class RIGELCORE_API DicomSeries : public Object
	{
	public:
		using Self = DicomSeries;

		/// @brief 인스턴스 생성을 위한 표준 매크로
		rgNewMacro(Self);

		/// @brief 클래스 이름을 반환하는 매크로
		rgClassNameMacro(DicomSeries);

	public:
		/**
		 * @brief 시리즈와 연결된 DICOM 데이터셋 객체를 가져옵니다. (읽기 전용)
		 * @return DicomDatasetConstPtr 포인터.
		 */
		DicomDatasetConstPtr getDataset() const;

		/**
		 * @brief 시리즈와 연결된 DICOM 데이터셋 객체를 가져옵니다.
		 * @return DicomDatasetPtr 포인터.
		 */
		DicomDatasetPtr getDataset();

	public:
		/** @name 환자 정보 (Patient Information) */
		///@{
		/** @brief 환자 고유 식별자(ID)를 반환합니다. */
		const String& getPatientID() const { return m_PatientID; }
		/** @brief 환자 고유 식별자(ID)를 설정합니다. */
		void setPatientID(const String& val) { m_PatientID = val; }
		/** @brief 환자 성명을 반환합니다. */
		const String& getPatientName() const { return m_PatientName; }
		/** @brief 환자 성명을 설정합니다. */
		void setPatientName(const String& val) { m_PatientName = val; }
		///@}

	public:
		/** @name 검사 정보 (Study Information) */
		///@{
		/** @brief 검사 인스턴스 UID(Study Instance UID)를 반환합니다. */
		const String& getStudyInstanceUID() const { return m_StudyID; }
		/** @brief 검사 인스턴스 UID를 설정합니다. */
		void setStudyInstanceUID(const String& val) { m_StudyID = val; }
		/** @brief 검사 식별자(Study ID)를 반환합니다. */
		const String& getStudyID() const { return m_StudyID; }
		/** @brief 검사 식별자(Study ID)를 설정합니다. */
		void setStudyID(const String& val) { m_StudyID = val; }
		/** @brief 검사에 대한 설명(Study Description)을 반환합니다. */
		const String& getStudyDescription() const { return m_StudyDescription; }
		/** @brief 검사에 대한 설명을 설정합니다. */
		void setStudyDescription(const String& val) { m_StudyDescription = val; }
		/** @brief 검사 수행 시간을 반환합니다. */
		const Time& getStudyTime() const { return m_StudyTime; }
		/** @brief 검사 수행 시간을 설정합니다. */
		void setStudyTime(const Time& val) { m_StudyTime = val; }
		///@}

	public:
		/** @name 시리즈 정보 (Series Information) */
		///@{
		/** @brief 시리즈 인스턴스 UID(Series Instance UID)를 반환합니다. */
		const String& getSeriesInstanceUID() const { return m_SeriesInstanceUID; }
		/** @brief 시리즈 인스턴스 UID를 설정합니다. */
		void setSeriesInstanceUID(const String& val) { m_SeriesInstanceUID = val; }
		/** @brief 시리즈 번호(Series Number)를 반환합니다. */
		const String& getSeriesNum() const { return m_SeriesNum; }
		/** @brief 시리즈 번호를 설정합니다. */
		void setSeriesNum(const String& val) { m_SeriesNum = val; }
		/** @brief 시리즈에 대한 설명(Series Description)을 반환합니다. */
		const String& getSeriesDescription() const { return m_SeriesDescription; }
		/** @brief 시리즈에 대한 설명을 설정합니다. */
		void setSeriesDescription(const String& val) { m_SeriesDescription = val; }
		/** @brief 시리즈 생성 시간을 반환합니다. */
		const Time& getSeriesTime() const { return m_SeriesTime; }
		/** @brief 시리즈 생성 시간을 설정합니다. */
		void setSeriesTime(const Time& val) { m_SeriesTime = val; }
		/** @brief 모달리티(Modality, 예: CT, MR, DX 등)를 반환합니다. */
		rg::String getModality() const { return m_Modality; }
		/** @brief 모달리티 정보를 설정합니다. */
		void setModality(rg::String val) { m_Modality = val; }
		///@}

	public:
		/** @brief DicomSeries 소멸자. */
		virtual ~DicomSeries();

	public:
		/**
		 * @brief 입력된 메타데이터가 현재 시리즈와 동일한 시리즈인지 확인합니다.
		 * @param patientID 비교할 환자 ID.
		 * @param studyID 비교할 검사 ID.
		 * @param seriesNum 비교할 시리즈 번호.
		 * @return 모두 일치하면 true, 아니면 false.
		 */
		bool isSameSeries(const String& patientID, const String& studyID, const String& seriesNum) const;

		/**
		 * @brief 대상 시리즈 객체가 현재 시리즈와 동일한지 확인합니다.
		 */
		bool isSameSeries(const DicomSeries& series) const;

		/**
		 * @brief 현재 시리즈에 포함된 파일(슬라이스)의 총 개수를 반환합니다.
		 */
		size_t numOfFiles() const;

		/**
		 * @brief 시리즈 리스트에 단일 파일을 추가합니다.
		 * @param filename 추가할 DICOM 파일의 전체 경로.
		 */
		void addFile(const String& filename);

		/**
		 * @brief 템플릿화된 파일 이름을 사용하여 여러 파일을 일괄 추가합니다.
		 * @param nameTempl 파일 이름 템플릿 (예: "img_%04d.dcm").
		 * @param start 시작 인덱스.
		 * @param count 추가할 파일의 개수.
		 */
		void addFiles(const String& nameTempl, const uint start, const uint count);

		/**
		 * @brief 관리 중인 모든 파일 리스트를 비웁니다.
		 */
		void removeAllFiles();

		/**
		 * @brief 파일 헤더로부터 DICOM 메타데이터를 로드하여 멤버 변수를 업데이트합니다.
		 */
		void loadDicomInfo();

		/**
		 * @brief 새로운 시리즈를 위한 고유 인스턴스 UID를 생성합니다.
		 */
		void generateSeriesUID();

		/**
		 * @brief [성능 최적화] 슬라이스의 물리적 좌표(Image Position Patient)를 기준으로 파일 리스트를 정렬합니다.
		 * @details CT 재구성 시 슬라이스 순서가 뒤섞이는 것을 방지하기 위해 반드시 호출해야 하는 함수입니다.
		 * 내부적으로 각 파일의 헤더를 최소한으로 파싱하여 좌표를 추출한 뒤 정렬을 수행합니다.
		 */
		void sortFilesByPosition();

	public:
		/**
		 * @brief 제공된 이미지 컬렉션을 개별 DICOM 파일들로 저장합니다.
		 * @param imgs 저장할 2D 이미지들이 담긴 컬렉션 포인터.
		 */
		void saveImages(Collection<BufferedImage2Ptr>::Pointer imgs);

		/**
		 * @brief 시리즈 내의 파일들을 2D 이미지 컬렉션으로 로드합니다.
		 * @param memType 메모리 할당 타입 (CPU/GPU).
		 * @param deviceID 장치 ID.
		 * @return 로드된 이미지 컬렉션의 스마트 포인터.
		 */
		Collection<BufferedImage2Ptr>::Pointer loadImages(RgMemType memType, int deviceID) const;

		/**
		 * @brief 3D 볼륨 데이터를 여러 슬라이스 파일로 분할하여 저장합니다.
		 * @param img 저장할 3D 이미지 객체 포인터.
		 * @param globalSliceIdx 저장 시 시작할 전역 슬라이스 인덱스 (기본값: 0).
		 */
		void saveVolume(const typename BufferedImage<3>::Pointer img, uint globalSliceIdx = 0);

		/**
		 * @brief 시리즈 내의 모든 슬라이스를 하나의 3D 볼륨 데이터로 결합하여 로드합니다.
		 * @param memType 메모리 할당 타입 (CPU/GPU).
		 * @param deviceID 장치 ID.
		 * @return 생성된 3D BufferedImage 객체.
		 */
		BufferedImage<3>::Pointer loadVolume(RgMemType memType, int deviceID) const;

		/**
		 * @brief 특정 볼륨 정보(기하 정보)를 유지하며 이미지 컬렉션을 슬라이스로 저장합니다.
		 * @param imgs 저장할 2D 이미지 컬렉션.
		 * @param volInfo 원본 볼륨의 Spacing, Origin 등을 담고 있는 정보 객체.
		 * @param globalSliceIdx 시작 슬라이스 인덱스.
		 */
		void saveSlices(Collection<BufferedImage2Ptr>::Pointer imgs, ImageInfo<3>::Pointer volInfo, uint globalSliceIdx);

	public:
		/**
		 * @brief 특정 데이터 타입(T)으로 3D 볼륨을 로드하는 유틸리티 템플릿 함수입니다.
		 * @tparam T 픽셀 데이터 타입 (float, short 등).
		 */
		template <typename T>
		typename Image<T, 3>::Pointer loadVolumeT(RgMemType memType, int deviceID) const
		{
			return std::static_pointer_cast<Image<T, 3>>(loadVolume(memType, deviceID));
		}

	private:
		/** @brief 시리즈의 현재 메타데이터를 DICOM 파일 헤더에 반영하여 저장합니다. */
		void saveDicomInfo();

	private:
		String m_PatientID;         ///< 환자 식별자 (Patient ID)
		String m_PatientName;       ///< 환자 성명 (Patient Name)
		String m_Modality;          ///< 장비 종류 (Modality: CT, MR 등)
		String m_StudyInstanceUID;  ///< 검사 인스턴스 고유 UID
		String m_StudyID;           ///< 검사 식별자 (Study ID)
		String m_StudyDescription;  ///< 검사 내용 설명
		rg::Time m_StudyTime;       ///< 검사 수행 일시

		String m_SeriesInstanceUID; ///< 시리즈 인스턴스 고유 UID
		String m_SeriesNum;         ///< 시리즈 번호
		String m_SeriesDescription; ///< 시리즈 내용 설명
		rg::Time m_SeriesTime;      ///< 시리즈 생성 일시

		DicomDatasetPtr m_dataset;  ///< 내부 DICOM 데이터셋 객체
		std::vector<String> m_filenames; ///< 시리즈에 속한 파일 경로 리스트

	private:
		/** @brief 기본 생성자. (내부 생성을 위해 private 처리) */
		DicomSeries();
	};
}