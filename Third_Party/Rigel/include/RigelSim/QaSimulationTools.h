#pragma once
#include "QaSimulationDataset.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelPipeline/RgImageSourceTool.h"

/** @brief QA 파일 sequence의 노출 좌표와 적분 시간을 복원하는 입력 도구.
 * @details 기존 Image2DSourceTool의 파일 목록과 RAW 설정을 사용한다. exposurePercent는
 * 항목 순서의 양수 오름차순 백분율, integrationIntervalsMs는 X-ray OFF 기준 시작/종료
 * ms 쌍을 공백으로 구분한다. 빈 문자열은 해당 metadata를 제공하지 않는다.
 * 파일 경로는 외부 공유 데이터 경로이며 package에 영상을 복제하지 않는다.
 * @code{.cpp}
 * auto source = QaSimulationSequenceSourceTool::New();
 * source->setImageFileList({L"D:/data/low_2x2.raw", L"D:/data/high_2x2.raw"});
 * source->setRawSize(rgSize2u(2, 2));
 * source->getParameters().getString(L"exposurePercent").set(L"10 100");
 * @endcode */
class RIGELSIM_API QaSimulationSequenceSourceTool : public rg::Image2DSourceTool
{
public:
	using Self = QaSimulationSequenceSourceTool; ///< 자기 타입.
	/** @brief 기본 설정의 공유 인스턴스를 만든다. */ rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */ rgClassNameMacro(QaSimulationSequenceSourceTool);
	/** @brief 파일 provider에 영속 metadata를 적용하고 timing 출력을 만든다.
	 * @param stopEvent 취소 신호. @return 실행 결과. 잘못된 좌표/개수는 실패로 기록한다. */
	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	/** @brief 파일 및 metadata 설정을 복사한다. @return runtime 출력이 없는 복사본. */
	rg::PipelineToolPtr copy() const override;
	/** @brief 원본 설정을 복사하고 출력을 초기화한다. @param rhs 같은 형식의 원본. */
	void copyFrom(const rg::PipelineTool* rhs) override;
protected:
	/** @brief 파일 source와 노출/시간 parameter, timing terminal을 구성한다. */
	QaSimulationSequenceSourceTool();
private:
	friend class cereal::access;
	template<class Archive> void save(Archive& archive, const uint) const { rgSerializeBaseObject(archive, "imageSource", rg::Image2DSourceTool); }
	template<class Archive> void load(Archive& archive, const uint) { rgSerializeBaseObject(archive, "imageSource", rg::Image2DSourceTool); }
	template<class Archive> static void load_and_construct(Archive& archive, cereal::construct<Self>& construct, const uint version)
	{ construct(); construct->load(archive, version); }
};

/** @brief QA sequence metadata 입력 도구의 registry factory.
 * @details 영상 생성 없이 파일을 읽는 도구이므로 추가 MC 라이선스는 요구하지 않는다. */
class RIGELSIM_API QaSimulationSequenceSourceToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = QaSimulationSequenceSourceToolFactory; ///< 자기 타입.
	/** @brief 공유 factory를 만든다. */ rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */ rgClassNameMacro(QaSimulationSequenceSourceToolFactory);
	/** @return 안정된 직렬화 도구 식별자. */ rg::String getToolTypeId() const override;
	/** @return 기본 설정의 QA sequence source. */ rg::PipelineToolPtr create() const override;
	/** @return 항상 true. 파일 입력에는 추가 라이선스를 요구하지 않는다. */ bool isAvailableUnderCurrentLicense() const override { return true; }
};
rgRegisterSerializableClass(QaSimulationSequenceSourceTool, rg::Image2DSourceTool, 0);

/** @brief 실행 중에만 유지하는 S01 데이터셋 전달 객체.
 * @details generation과 영상은 package/copy에 포함하지 않는다. */
class RIGELSIM_API QaSimulationDataObject : public rg::PipelineDataObject
{
public:
	using Self = QaSimulationDataObject; ///< 자기 타입.
	/** @brief 공유 소유권의 기본 인스턴스를 생성한다. */
	rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */
	rgClassNameMacro(QaSimulationDataObject);
	std::shared_ptr<const qasim::Dataset> dataset; ///< 완료 데이터셋의 공유 읽기 전용 소유권.
protected:
	/** @brief QA dataset terminal descriptor를 초기화한다. */
	QaSimulationDataObject();
};

/** @brief 공통 장비 상태로 S01 58장을 생성하는 source Tool.
 * @details spectrum snapshot을 package asset에 저장한다. 진행률과 취소를 전달하며 실패 시 output을 지운다. */
class RIGELSIM_API QaSimulationAcquisitionTool : public rg::PipelineTool
{
public:
	using Self = QaSimulationAcquisitionTool; ///< 자기 타입.
	/** @brief 공유 소유권의 기본 인스턴스를 생성한다. */
	rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */
	rgClassNameMacro(QaSimulationAcquisitionTool);
	/** @brief 전체 S01을 생성하며 완료된 payload만 게시한다.
	 * @param stopEvent 취소 신호.
	 * @return 성공·실패·취소와 완료 output. 실패는 결과에 기록한다. */
	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	/** @brief 설정과 spectrum snapshot만 복사한다.
	 * @return runtime output이 없는 새 Tool. */
	rg::PipelineToolPtr copy() const override;
	/** @brief 설정을 복사하며 runtime output을 제거한다.
	 * @param rhs 같은 타입의 원본 Tool. */
	void copyFrom(const rg::PipelineTool* rhs) override;
	/** @brief 새 전체 실행에서 MC를 생략하지 않도록 true를 반환한다.
	 * @return 항상 true. */
	bool hasInputSnapshotChanged() const override;
	/** @brief parameter grid 값을 검증 가능한 domain 설정으로 변환한다.
	 * @return 현재 설정.
	 * @throws std::exception 잘못된 수치 문자열 또는 설정. */
	qasim::Config configuration() const;
	/** @brief spectrum bytes와 SHA256을 Tool 소유 asset에 기록한다.
	 * @param context package asset 저장 위치.
	 * @param error 선택적 오류 메시지 출력.
	 * @return 성공 여부. */
	bool saveExternalAssets(const rg::PipelineSerializationContext& context, rg::String* error = nullptr) const override;
	/** @brief 저장된 spectrum hash를 확인하고 원본 경로 없이 복원한다.
	 * @param context package asset 읽기 위치.
	 * @param error 선택적 오류 메시지 출력.
	 * @return 무결성 검증 및 복원 성공 여부. */
	bool loadExternalAssets(const rg::PipelineSerializationContext& context, rg::String* error = nullptr) override;
	/** @brief Tool 설정을 기본 package archive 형식으로 직렬화한다. */
	rgPipelineToolDefaultSerialization(QaSimulationAcquisitionTool);
protected:
	/** @brief 일반 parameter grid와 dataset terminal을 만든다. */
	QaSimulationAcquisitionTool();
	/** @brief 실제 Geant4 호출 testing seam.
	 * @param config 공통 설정.
	 * @param shot 촬영 역할과 seed.
	 * @param photons 이 촬영의 실제 광자 수.
	 * @param spectrumPath CSV snapshot 경로.
	 * @param cancel 선택적 취소 predicate.
	 * @param progress 선택적 진행률 callback.
	 * @return 픽셀별 누적 에너지.
	 * @throws std::exception MC 실패 또는 취소. */
	virtual std::vector<float> executeTransport(const qasim::Config& config, const qasim::Shot& shot,
		std::uint64_t photons, const rg::String& spectrumPath, const qasim::Cancel& cancel, const qasim::Progress& progress);
private:
	std::string spectrumBytes() const;
	mutable std::string m_spectrumBytes;
	mutable rg::String m_snapshotSource;
};

/** @brief 완료 dataset을 generation별 폴더에 게시하는 sink Tool.
 * @details 동일 generation의 재발행과 불완전 입력을 거부한다. */
class RIGELSIM_API QaSimulationWriterTool : public rg::PipelineTool
{
public:
	using Self = QaSimulationWriterTool; ///< 자기 타입.
	/** @brief 공유 소유권의 기본 인스턴스를 생성한다. */
	rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */
	rgClassNameMacro(QaSimulationWriterTool);
	/** @brief 파일 게시 후 검증된 file provider를 output으로 제공한다.
	 * @param stopEvent 취소 신호.
	 * @return 성공·실패·취소와 완료 provider. 실패는 결과에 기록한다. */
	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	/** @brief 저장 위치 설정만 복사한다.
	 * @return runtime output이 없는 새 Tool. */
	rg::PipelineToolPtr copy() const override;
	/** @brief parameter grid와 terminal 설정을 복사한다.
	 * @param rhs 같은 타입의 원본 Tool. */
	void copyFrom(const rg::PipelineTool* rhs) override;
	/** @brief Tool 설정을 기본 package archive 형식으로 직렬화한다. */
	rgPipelineToolDefaultSerialization(QaSimulationWriterTool);
protected:
	/** @brief dataset 입력과 file provider 출력을 만든다. */
	QaSimulationWriterTool();
};

/** @brief S01 촬영 도구의 팩터리. */
class RIGELSIM_API QaSimulationAcquisitionToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = QaSimulationAcquisitionToolFactory; ///< 자기 타입.
	/** @brief 공유 소유권의 기본 인스턴스를 생성한다. */
	rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */
	rgClassNameMacro(QaSimulationAcquisitionToolFactory);
	/** @brief 안정된 Tool ID.
	 * @return 직렬화와 registry에서 사용하는 식별자. */
	rg::String getToolTypeId() const override;
	/** @brief 새 acquisition Tool.
	 * @return 기본 설정의 acquisition Tool. */
	rg::PipelineToolPtr create() const override;
	/** @brief MC backend와 동일한 AAR 또는 MBIR 요구.
	 * @return 현재 라이선스로 사용 가능하면 true. */
	bool isAvailableUnderCurrentLicense() const override;
	/** @brief 요구 라이선스 설명.
	 * @return 사용 가능하면 빈 문자열, 아니면 필요한 라이선스 안내. */
	rg::String getLicenseRequirementMessage() const override;
};
/** @brief S01 저장 도구의 팩터리. */
class RIGELSIM_API QaSimulationWriterToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = QaSimulationWriterToolFactory; ///< 자기 타입.
	/** @brief 공유 소유권의 기본 인스턴스를 생성한다. */
	rgNewMacro(Self);
	/** @brief 런타임 클래스 식별자를 제공한다. */
	rgClassNameMacro(QaSimulationWriterToolFactory);
	/** @brief 안정된 Tool ID.
	 * @return 직렬화와 registry에서 사용하는 식별자. */
	rg::String getToolTypeId() const override;
	/** @brief 새 writer Tool.
	 * @return 기본 설정의 writer Tool. */
	rg::PipelineToolPtr create() const override;
	/** @brief 파일 기록은 추가 라이선스를 요구하지 않는다.
	 * @return 항상 true. */
	bool isAvailableUnderCurrentLicense() const override { return true; }
};
rgRegisterSerializableClass(QaSimulationAcquisitionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(QaSimulationWriterTool, rg::PipelineTool, 0);
