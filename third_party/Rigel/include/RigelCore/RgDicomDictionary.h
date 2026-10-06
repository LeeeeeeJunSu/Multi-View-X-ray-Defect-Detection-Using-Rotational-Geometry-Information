#pragma once
#include "RgDicomSeries.h"

namespace rg
{
	rgPointerDeclaration(DicomDictionary);

	/**
	 * @ingroup CoreClass
	 * @brief DICOM 데이터베이스/디렉토리를 관리하고 시리즈별로 분류하는 클래스입니다.
	 *
	 * DicomDictionary 클래스는 지정된 디렉토리 내의 모든 DICOM 파일을 스캔하여
	 * 동일한 Series Instance UID를 가진 파일들을 그룹화하고, 이를 DicomSeries 객체 리스트로 관리합니다.
	 * 대량의 의료 영상을 자동으로 로드하여 DICOM 계층 구조(Patient -> Study -> Series)에 따라
	 * 체계적으로 접근할 수 있는 인터페이스를 제공합니다.
	 * * @note CT 재구성 소프트웨어에서는 특정 폴더 내의 수많은 슬라이스 중 유효한 시리즈를
	 * 선별하는 첫 번째 관문 역할을 수행합니다.
	 */
	class RIGELCORE_API DicomDictionary
	{
	public:
		using Self = DicomDictionary;

		/// @brief 인스턴스 생성을 위한 표준 매크로
		rgNewMacro(Self);

		/// @brief 클래스 이름을 반환하는 매크로 (객체 식별 및 디버깅용)
		rgClassNameMacro(DicomDictionary);

	public:
		/**
		 * @brief DicomDictionary 소멸자. 관리 중인 모든 DicomSeries 인스턴스를 안전하게 해제합니다.
		 */
		~DicomDictionary();

	public:
		/**
		 * @brief 지정된 디렉토리 내의 DICOM 파일들을 스캔하여 분류합니다.
		 * @details 각 파일의 헤더를 읽어 Series Instance UID 등을 기준으로 그룹화 작업을 수행합니다.
		 * 스캔이 완료되면 내부의 m_dicomSeries 리스트가 갱신됩니다.
		 * * @param dcmDir DICOM 파일들이 위치한 루트 디렉토리 경로.
		 * @param recursive true일 경우 하위 디렉토리까지 모두 탐색하며, false일 경우 현재 디렉토리만 스캔합니다.
		 * * @note 이 과정에서 DicomSeries::sortFilesByPosition() 등을 호출하여 각 시리즈 내 슬라이스들을
		 * 기하학적 순서대로 정렬하는 과정이 포함될 수 있습니다.
		 */
		void open(const String& dcmDir, bool recursive);

		/**
		 * @brief 스캔된 총 시리즈(DicomSeries)의 개수를 반환합니다.
		 * @return 탐색된 시리즈의 총 개수 (size_t 타입).
		 */
		size_t numOfSeries() const { return m_dicomSeries.size(); }

		/**
		 * @brief 특정 인덱스에 해당하는 시리즈 객체를 상수 포인터로 가져옵니다. (읽기 전용)
		 * @param idx 가져올 시리즈의 인덱스 (0 ~ numOfSeries()-1).
		 * @return 해당 인덱스의 DicomSeriesConstPtr 객체 포인터. 인덱스가 범위를 벗어날 경우 동작은 구현부에 정의됩니다.
		 */
		DicomSeriesConstPtr getSeries(int idx) const;

		/**
		 * @brief 특정 인덱스에 해당하는 시리즈 객체를 가져옵니다. (수정 가능)
		 * @param idx 가져올 시리즈의 인덱스 (0 ~ numOfSeries()-1).
		 * @return 해당 인덱스의 DicomSeriesPtr 객체 포인터.
		 */
		DicomSeriesPtr getSeries(int idx);

	private:
		/**
		 * @brief 기본 생성자. (Factory 패턴을 위해 외부 생성을 제한)
		 */
		DicomDictionary();

	private:
		/// @brief 탐색된 DICOM 시리즈들의 스마트 포인터 리스트
		std::vector<DicomSeriesPtr> m_dicomSeries;
	};
}