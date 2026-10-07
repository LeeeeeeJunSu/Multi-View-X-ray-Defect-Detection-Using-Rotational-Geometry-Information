#pragma once

#include "RgCtVolumeWriteTool.h"

namespace rg
{
	rgPointerDeclaration(CtVolumeListWriteTool);
	rgPointerDeclaration(CtVolumeListWriteToolFactory);

	/**
	 * @brief CT 재구성 볼륨 목록을 볼륨별 하위 폴더에 저장하는 Sink Tool이다.
	 *
	 * @details 입력 `volumeList`의 각 float attenuation 볼륨을 `CtVolumeWriteTool`과
	 * 동일한 변환 및 파일 배치 파라미터로 저장한다. 출력 루트 아래에는 볼륨
	 * 이름을 사용한 하위 폴더를 만들며, 빈 이름·파일 시스템 금지문자·중복 이름은
	 * 안전한 이름으로 보정한다.
	 *
	 * 필수 입력은 하나 이상의 할당된 float 감쇠 계수 볼륨을 담은
	 * `PipelineVolumeListDataObject`이다. 검증된 입력은 host 메모리 볼륨이며, 목록
	 * 순서대로 저장하고 입력 볼륨은 변경하지 않는다. 출력 루트 폴더는 실행 전에
	 * 설정해야 하며 존재하지 않으면 생성한다.
	 *
	 * 하위 폴더 이름의 금지문자는 `_`로 바꾸고, 빈 이름은 `Volume N`으로
	 * 대체한다. Windows 예약 이름에는 앞에 `_`를 붙이고, 대소문자를 구분하지
	 * 않는 중복 이름에는 `_2`, `_3` 순으로 접미사를 붙인다.
	 *
	 * 취소나 실패 시 이미 생성된 하위 폴더와 파일은 삭제하지 않는다.
	 *
	 * @code{.cpp}
	 * auto writer = rg::CtVolumeListWriteTool::New();
	 * writer->setDirectory(L"D:\\Output");
	 * writer->setLayout(rg::CtVolumeWriteLayout::SingleVolume);
	 * writer->setInputTerminalData("volumeList", volumeListData);
	 * rg::Win32Event stopEvent;
	 * stopEvent.reset();
	 * auto result = writer->run(stopEvent);
	 * @endcode
	 *
	 * @note RIL_CT 라이선스가 필요하다.
	 * @see rg::CtVolumeWriteTool
	 * @ingroup RadClass
	 */
	class RIGELRADEX_API CtVolumeListWriteTool : public PipelineTool
	{
	public:
		/// @brief 현재 클래스 타입이다.
		using Self = CtVolumeListWriteTool;
		/// @brief 참조 카운트 스마트 포인터 타입이다.
		using Pointer = CtVolumeListWriteToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(CtVolumeListWriteTool);

	public:
		/// @brief 툴을 파괴한다.
		~CtVolumeListWriteTool() override;

		/**
		 * @brief 볼륨 목록을 지정된 출력 폴더에 저장한다.
		 * @param stopEvent 실행 취소를 확인할 이벤트이다.
		 * @return 성공, 실패 또는 취소 상태를 담은 실행 결과이다. 입력 누락·빈
		 * 목록·경로 오류·라이선스 부족은 실패, `stopEvent`는 취소 상태를 반환한다.
		 * @note 실패나 취소 전에 저장된 파일은 유지된다.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		/**
		 * @brief 현재 툴의 설정을 복사한다.
		 * @return 파라미터 설정을 복사한 새 툴이다.
		 */
		PipelineToolPtr copy() const override;

		/**
		 * @brief 출력 픽셀 값의 변환 모드를 설정한다.
		 * @param mode 출력 변환 모드이다. 기본값은 `Hounsfield`이다.
		 */
		void setOutputMode(CtVolumeWriteMode mode);
		/// @brief 현재 출력 픽셀 값의 변환 모드를 반환한다.
		/// @return 현재 출력 변환 모드이다.
		CtVolumeWriteMode getOutputMode() const;

		/// @brief `Hounsfield` 모드의 물 감쇠 계수를 설정한다.
		/// @param value 0보다 큰 물의 감쇠 계수로, 기본값은 0.01이다.
		void setWaterCoefficient(float value);
		/// @brief `Hounsfield` 모드의 물 감쇠 계수를 반환한다.
		/// @return HU 변환에 사용하는 물의 감쇠 계수이다.
		float getWaterCoefficient() const;

		/// @brief `AttenuationShort` 모드의 이득을 설정한다.
		/// @param value attenuation 변환에 적용할 이득으로, 기본값은 1이다.
		void setGain(float value);
		/// @brief `AttenuationShort` 모드의 이득을 반환한다.
		/// @return attenuation 변환에 적용하는 이득이다.
		float getGain() const;

		/// @brief `AttenuationShort` 모드의 옵셋을 설정한다.
		/// @param value attenuation 변환에 적용할 옵셋으로, 기본값은 0이다.
		void setOffset(float value);
		/// @brief `AttenuationShort` 모드의 옵셋을 반환한다.
		/// @return attenuation 변환에 적용하는 옵셋이다.
		float getOffset() const;

		/// @brief 볼륨별 하위 폴더를 생성할 출력 루트 폴더를 설정한다.
		/// @param directory 출력 루트 폴더이다. 실행 전에 빈 값이 아니어야 한다.
		void setDirectory(const String& directory);
		/// @brief 현재 출력 루트 폴더를 반환한다.
		/// @return 툴 내부 파라미터가 소유하는 출력 폴더 문자열 참조이다.
		const String& getDirectory() const;

		/// @brief 각 하위 폴더의 파일 이름 접두사를 설정한다.
		/// @param prefix 파일 이름 접두사로, 기본값은 `volume`이다.
		void setFileNamePrefix(const String& prefix);
		/// @brief 현재 파일 이름 접두사를 반환한다.
		/// @return 툴 내부 파라미터가 소유하는 파일 이름 접두사 문자열 참조이다.
		const String& getFileNamePrefix() const;

		/// @brief 파일 배치 방식을 설정한다.
		/// @param layout 슬라이스별 파일 또는 단일 볼륨 파일 배치로, 기본값은 `Slices`이다.
		void setLayout(CtVolumeWriteLayout layout);
		/// @brief 현재 파일 배치 방식을 반환한다.
		/// @return 현재 파일 배치 방식이다.
		CtVolumeWriteLayout getLayout() const;

		/// @brief `Slices` 배치의 첫 파일 번호를 설정한다.
		/// @param index 0 이상의 시작 번호로, 기본값은 0이다. `SingleVolume`에서는 사용하지 않는다.
		void setStartIndex(int index);
		/// @brief `Slices` 배치의 현재 시작 번호를 반환한다.
		/// @return 현재 슬라이스 시작 번호이다.
		int getStartIndex() const;

		rgPipelineToolDefaultSerialization(CtVolumeListWriteTool);

	protected:
		/// @brief 입력 터미널과 기본 저장 파라미터를 초기화한다.
		CtVolumeListWriteTool();
	};

	/**
	 * @brief `CtVolumeListWriteTool`을 생성하고 CT 라이선스 요구를 제공한다.
	 * @ingroup RadClass
	 */
	class RIGELRADEX_API CtVolumeListWriteToolFactory : public PipelineToolFactory
	{
	public:
		/// @brief 현재 클래스 타입이다.
		using Self = CtVolumeListWriteToolFactory;
		/// @brief 참조 카운트 스마트 포인터 타입이다.
		using Pointer = CtVolumeListWriteToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(CtVolumeListWriteToolFactory);
		rgToolRequiresFeatures();

	public:
		/// @brief 팩토리를 파괴한다.
		~CtVolumeListWriteToolFactory() override;
		/// @brief 툴 타입 식별자를 반환한다.
		/// @return `rigel.radex.ctVolumeListWrite` 툴 타입 식별자이다.
		String getToolTypeId() const override;
		/// @brief 기본 파라미터를 가진 새 툴을 생성한다.
		/// @return 기본 파라미터로 생성한 `CtVolumeListWriteTool`이다.
		PipelineToolPtr create() const override;

	protected:
		/// @brief RIL_CT 라이선스 요구 정보를 초기화한다.
		CtVolumeListWriteToolFactory();
	};
}

rgRegisterSerializableClass(rg::CtVolumeListWriteTool, rg::PipelineTool, 0);
