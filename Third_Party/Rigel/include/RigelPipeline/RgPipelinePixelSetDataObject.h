#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgPointSet.h"

namespace rg
{
	rgPointerDeclaration(PipelinePixelSetDataObject);

	/**
	 * @brief 영상 화소 좌표와 화소당 값 하나를 묶어 Tool 사이로 전달하는 범용 payload 이다.
	 *
	 * PipelinePixelSetDataObject 는 "어떤 판정을 통과하지 못한 화소들"처럼 영상 전체가 아니라
	 * 성긴 화소 집합만 내보내야 하는 Tool 의 공통 출력 계약이다. 좌표는 라이브러리 규약 컨테이너
	 * RgPointDataSet2f 에 담기며, 좌표 성분은 float 이지만 값은 항상 영상 화소 인덱스이다.
	 * 실수 좌표를 다루는 특징점 집합과는 이 점에서 구별된다.
	 *
	 * @details
	 * memtype 계약은 다음과 같다. 생산자는 입력 영상의 memtype 을 그대로 둔 채 point set 을
	 * 만들고, 이 wrapper 는 memtype 을 바꾸지 않는다. 따라서 데이터에 접근하는 쪽이
	 * PointSet::downloadPoints() 와 PointDataSet::downloadData() 로 host 로 내려받아 사용한다.
	 * 좌표가 어느 영상에 속하는지는 point set 에 들어 있지 않으므로 wrapper 가 imageSize 로
	 * 함께 전달하며, 소비자는 자신의 영상 크기와 일치하는지 검증할 책임을 진다.
	 *
	 * shape descriptor 는 재정의하지 않는다. 화소 집합은 성긴 데이터라 영상 크기로 처리 비용을
	 * 추정할 수 없기 때문이며, 다른 비영상 payload 와 같은 취급이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelinePixelSetDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelinePixelSetDataObject;
		using Pointer = PipelinePixelSetDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelinePixelSetDataObject);

	public:
		/**
		 * @brief 터미널 연결 호환성 판단에 쓰는 데이터 타입 문자열을 반환한다.
		 * @return L"PixelSet2D".
		 */
		static const String& DataType();

		/**
		 * @brief 화소 집합 데이터 객체를 소멸한다.
		 */
		~PipelinePixelSetDataObject() override;

		/**
		 * @brief 화소 집합 payload 를 담은 출력 DataObject 를 만든다.
		 * @param terminalId 이 데이터를 내보내는 터미널의 ID.
		 * @param displayName UI 에 표시할 이름.
		 * @param pixels 좌표와 값이 담긴 point data set. memtype 은 바꾸지 않고 그대로 보관한다.
		 * @param imageSize 좌표가 속한 영상의 크기.
		 * @param valueName 값의 의미를 나타내는 이름이다. 비어 있어도 된다.
		 * @return 생성된 출력 DataObject.
		 * @exception rg::InvalidArgument pixels 가 null 이면 던진다.
		 */
		static Pointer Create(const String& terminalId, const String& displayName,
			RgPointDataSet2fPtr pixels, const RgSize2u& imageSize, const String& valueName);

		/**
		 * @brief 보관 중인 화소 집합을 반환한다.
		 * @return 좌표와 값이 담긴 point data set. 생산자가 만든 memtype 그대로이다.
		 */
		const RgPointDataSet2fPtr& getPixels() const;

		/**
		 * @brief 좌표가 속한 영상의 크기를 반환한다.
		 * @return 영상 크기.
		 */
		const RgSize2u& getImageSize() const;

		/**
		 * @brief 값의 의미를 나타내는 이름을 반환한다.
		 * @return 값 이름. 지정하지 않았으면 빈 문자열이다.
		 */
		const String& getValueName() const;

		/**
		 * @brief 보관 중인 화소 개수를 반환한다.
		 * @return 화소 개수.
		 */
		size_t getPixelCount() const;

	protected:
		PipelinePixelSetDataObject();

	private:
		RgPointDataSet2fPtr m_pixels;
		RgSize2u m_imageSize;
		String m_valueName;
	};
}
