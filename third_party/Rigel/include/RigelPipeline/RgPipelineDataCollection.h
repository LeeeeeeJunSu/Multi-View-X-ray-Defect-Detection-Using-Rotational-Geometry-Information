#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgBasicDefs.h"
#include <cstddef>

namespace rg
{
	/**
	 * @brief 컬렉션 항목을 실체화할 때 사용할 로드 옵션이다.
	 * @details 지연 로딩 컬렉션(파일 목록 등)에서만 의미가 있고, 이미 메모리에 있는
	 * 컬렉션은 이 옵션을 무시할 수 있다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineCollectionItemLoadOptions
	{
		RgMemType MemType = RgMemHost; ///< 항목을 실체화할 메모리 공간.
		int DeviceId = 0; ///< GPU 메모리를 사용할 때의 device 번호.
	};

	/**
	 * @brief 항목 단위로 반복 처리할 수 있는 PipelineDataObject 컬렉션 인터페이스이다.
	 *
	 * 시퀀스나 파일 목록처럼 여러 항목을 담는 데이터 객체가 이 인터페이스를 함께 구현하면
	 * 반복 실행 Tool이 구체 타입을 알지 못한 채 항목을 하나씩 꺼내 처리할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineDataObjectCollection
	{
	public:
		virtual ~PipelineDataObjectCollection() = default;

		/**
		 * @brief 컬렉션 항목 수를 반환한다.
		 * @return 항목 개수.
		 */
		virtual size_t getItemCount() const = 0;

		/**
		 * @brief 항목이 실체화될 때의 데이터 타입 문자열을 반환한다.
		 * @return 항목 데이터 타입. 예: "Image2D".
		 */
		virtual String getItemDataType() const = 0;

		/**
		 * @brief 항목 이름을 반환한다.
		 * @param index 항목 인덱스.
		 * @return 항목 이름. 범위를 벗어나면 빈 문자열이다.
		 */
		virtual String getItemName(size_t index) const = 0;

		/**
		 * @brief 항목을 PipelineDataObject로 실체화한다.
		 * @details 로드 실패는 예외로 전파하며 호출자가 오류 정책에 따라 처리한다.
		 * @param index 항목 인덱스.
		 * @param options 실체화에 사용할 로드 옵션.
		 * @return 실체화된 데이터 객체. 범위를 벗어나면 nullptr이다.
		 */
		virtual PipelineDataObjectPtr getItem(size_t index,
			const PipelineCollectionItemLoadOptions& options) const = 0;
	};
}
