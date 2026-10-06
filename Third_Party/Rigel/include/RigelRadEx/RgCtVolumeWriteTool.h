#pragma once
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(CtVolumeWriteTool);
	rgPointerDeclaration(CtVolumeWriteToolFactory);

	/**
	 * @brief CT 볼륨을 디스크에 저장할 때 사용할 출력 값 변환 방식이다.
	 * @ingroup RadEx
	 */
	enum class CtVolumeWriteMode
	{
		Hounsfield, ///< CT number(HU)로 변환해 저장한다.
		AttenuationShort ///< attenuation 에 gain/offset 을 적용해 저장한다.
	};

	/**
	 * @brief CT 볼륨 파일 배치 방식이다.
	 * @ingroup RadEx
	 */
	enum class CtVolumeWriteLayout
	{
		Slices, ///< 슬라이스마다 raw 파일을 하나씩 만든다.
		SingleVolume ///< 볼륨 전체를 raw 파일 하나로 만든다.
	};

	/**
	 * @brief CT 재구성 볼륨을 signed short raw 파일로 저장하는 Sink Tool 이다.
	 *
	 * 입력 `volume` 은 **host float attenuation 볼륨**을 전제로 한다. 3D 데이터 객체에는 도메인
	 * 태그가 없어 실행 시점에 attenuation 여부를 검증할 수 없으므로, 상류에서 attenuation 볼륨을
	 * 공급해야 한다(FdkReconToolGroup 의 `volume` 출력이 이 전제를 만족한다).
	 *
	 * 출력 픽셀 타입은 항상 signed short 이다.
	 * - Hounsfield: `(mu - muWater) / muWater * 1000`. 기존 HU sink 와 같은 규약을 유지하므로
	 *   상한(32767)만 클램프하고 하한은 클램프하지 않는다.
	 * - AttenuationShort: `mu * gain + offset`. 공식은 기존 gain/offset sink 와 같지만, 이 Tool 은
	 *   오버플로를 막기 위해 양단([-32768, 32767])을 클램프한다.
	 *
	 * 실행 취소나 실패 시 이미 기록된 파일은 지우지 않는다(부분 파일 잔존 허용). 결과 메시지에
	 * 이를 명시한다.
	 *
	 * @note 검증된 입력은 **host 메모리 볼륨**이다. 변환·저장 경로 자체는 GPU 볼륨도 처리하도록
	 * 작성했지만(슬라이스 단위 download/upload, 커널의 memType 분기), GPU 볼륨 + SingleVolume
	 * 저장 조합은 테스트로 확인하지 않았다. 상류 Tool 은 host 볼륨을 공급하는 것을 권장한다.
	 * @note RIL_CT 라이선스가 필요하다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API CtVolumeWriteTool : public PipelineTool
	{
	public:
		using Self = CtVolumeWriteTool;
		using Pointer = CtVolumeWriteToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(CtVolumeWriteTool);

	public:
		~CtVolumeWriteTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOutputMode(CtVolumeWriteMode mode);
		CtVolumeWriteMode getOutputMode() const;

		/// HU 변환에 사용할 물의 감쇠계수이다. 0 나눗셈을 막기 위해 최소값은 1e-6 이다.
		void setWaterCoefficient(float value);
		float getWaterCoefficient() const;

		void setGain(float value);
		float getGain() const;

		void setOffset(float value);
		float getOffset() const;

		void setDirectory(const String& directory);
		const String& getDirectory() const;

		void setFileNamePrefix(const String& prefix);
		const String& getFileNamePrefix() const;

		void setLayout(CtVolumeWriteLayout layout);
		CtVolumeWriteLayout getLayout() const;

		/// Slices 배치에서 첫 슬라이스 파일에 붙일 번호이다.
		void setStartIndex(int index);
		int getStartIndex() const;

		rgPipelineToolDefaultSerialization(CtVolumeWriteTool);

	protected:
		CtVolumeWriteTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API CtVolumeWriteToolFactory : public PipelineToolFactory
	{
	public:
		using Self = CtVolumeWriteToolFactory;
		using Pointer = CtVolumeWriteToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(CtVolumeWriteToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~CtVolumeWriteToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		CtVolumeWriteToolFactory();
	};
}

rgRegisterSerializableClass(rg::CtVolumeWriteTool, rg::PipelineTool, 0);
