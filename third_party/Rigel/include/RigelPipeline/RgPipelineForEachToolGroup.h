#pragma once
#include "RgPipelineDataCollection.h"
#include "RgPipelineToolGroup.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineForEachToolGroup);
	rgPointerDeclaration(PipelineForEachToolGroupFactory);

	/**
	 * @brief ForEach ToolGroup의 항목 결과 수집 방식이다.
	 * @ingroup Pipeline
	 */
	enum class PipelineForEachOutputMode
	{
		Collect, ///< 항목 출력을 하나의 2D 영상 시퀀스로 모은다.
		SinkOnly ///< 항목 출력을 모으지 않는다. 내부 Tool이 직접 저장하는 경우에 사용한다.
	};

	/**
	 * @brief ForEach ToolGroup의 항목 오류 처리 정책이다.
	 * @ingroup Pipeline
	 */
	enum class PipelineForEachErrorPolicy
	{
		FailFast, ///< 첫 실패에서 즉시 중단한다.
		ContinueOnError ///< 실패를 기록하고 남은 항목을 계속 처리한다.
	};

	/**
	 * @brief ForEach ToolGroup이 항목을 실체화할 메모리 공간이다.
	 * @ingroup Pipeline
	 */
	enum class PipelineForEachLoadMemoryType
	{
		Host, ///< host 메모리에 로드한다.
		Gpu ///< GPU 메모리에 로드한다.
	};

	/**
	 * @brief 입력 컬렉션의 항목마다 내부 Tool 그래프를 반복 실행하는 복합 Tool.
	 *
	 * 고정 입력 "collection"은 2D 영상 시퀀스 또는 2D 영상 파일 목록을 받고, 항목을 하나씩
	 * 실체화해 지정한 내부 입력 터미널에 주입한 뒤 내부 그래프를 실행한다. Collect 모드에서는
	 * 지정한 내부 출력을 host 메모리로 복제해 고정 출력 "sequence"에 모은다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineForEachToolGroup : public PipelineToolGroup
	{
	public:
		using Self = PipelineForEachToolGroup;
		using Pointer = PipelineForEachToolGroupPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineForEachToolGroup);

	public:
		~PipelineForEachToolGroup() override;

		/**
		 * @brief 고정 입력 터미널 ID를 반환한다.
		 * @return "collection".
		 */
		static const String& CollectionInputTerminalId();

		/**
		 * @brief 고정 출력 터미널 ID를 반환한다.
		 * @return "sequence".
		 */
		static const String& SequenceOutputTerminalId();

		/**
		 * @brief 매 항목마다 데이터를 주입할 내부 입력 터미널을 추가한다.
		 * @details 대상 입력은 내부 연결 source가 없어야 하고 입력 boundary mapping과 겹치지 않아야 한다.
		 * @param internalTool 내부 Tool.
		 * @param internalInputId 내부 입력 터미널 ID.
		 * @return 추가에 성공하면 true이다.
		 */
		bool addIterationInputBinding(PipelineToolPtr internalTool, const String& internalInputId);

		/**
		 * @brief 모든 iteration 입력 바인딩을 제거한다.
		 */
		void clearIterationInputBindings();

		/**
		 * @brief iteration 입력 바인딩 개수를 반환한다.
		 * @return 바인딩 개수.
		 */
		size_t numberOfIterationInputBindings() const;

		/**
		 * @brief iteration 입력 바인딩 대상 Tool을 반환한다.
		 * @param index 바인딩 인덱스.
		 * @return 대상 Tool. 없으면 nullptr이다.
		 */
		PipelineToolPtr getIterationInputBindingTool(size_t index) const;

		/**
		 * @brief iteration 입력 바인딩 대상 터미널 ID를 반환한다.
		 * @param index 바인딩 인덱스.
		 * @return 대상 터미널 ID. 없으면 빈 문자열이다.
		 */
		String getIterationInputBindingTerminalId(size_t index) const;

		/**
		 * @brief Collect 모드에서 수집할 내부 출력 터미널을 지정한다.
		 * @param internalTool 내부 Tool.
		 * @param internalOutputId 내부 출력 터미널 ID.
		 * @return 지정에 성공하면 true이다.
		 */
		bool setIterationOutputSource(PipelineToolPtr internalTool, const String& internalOutputId);

		/**
		 * @brief 수집 대상 내부 출력 지정을 해제한다.
		 */
		void clearIterationOutputSource();

		/**
		 * @brief 수집 대상 내부 Tool을 반환한다.
		 * @return 대상 Tool. 지정되지 않았으면 nullptr이다.
		 */
		PipelineToolPtr getIterationOutputSourceTool() const;

		/**
		 * @brief 수집 대상 내부 출력 터미널 ID를 반환한다.
		 * @return 대상 터미널 ID. 지정되지 않았으면 빈 문자열이다.
		 */
		String getIterationOutputSourceTerminalId() const;

		/**
		 * @brief 항목 결과 수집 방식을 반환한다.
		 * @return 수집 방식.
		 */
		PipelineForEachOutputMode getOutputMode() const;

		/**
		 * @brief 항목 결과 수집 방식을 설정한다.
		 * @param mode 새 수집 방식.
		 */
		void setOutputMode(PipelineForEachOutputMode mode);

		/**
		 * @brief 항목 오류 처리 정책을 반환한다.
		 * @return 오류 처리 정책.
		 */
		PipelineForEachErrorPolicy getErrorPolicy() const;

		/**
		 * @brief 항목 오류 처리 정책을 설정한다.
		 * @param policy 새 오류 처리 정책.
		 */
		void setErrorPolicy(PipelineForEachErrorPolicy policy);

		/**
		 * @brief 항목 실체화에 사용할 메모리 공간을 반환한다.
		 * @return 메모리 공간.
		 */
		PipelineForEachLoadMemoryType getLoadMemoryType() const;

		/**
		 * @brief 항목 실체화에 사용할 메모리 공간을 설정한다.
		 * @param memoryType 새 메모리 공간.
		 */
		void setLoadMemoryType(PipelineForEachLoadMemoryType memoryType);

		/**
		 * @brief 출력 boundary 터미널 추가를 거부한다.
		 * @details 항목마다 내부 실행이 반복되어 마지막 항목 값으로 덮이므로 의미가 없다.
		 * 수집 출력은 고정 "sequence" 터미널 하나뿐이다.
		 * @return 항상 nullptr이다.
		 */
		PipelineTerminalPtr addOutputBoundaryTerminal(PipelineToolPtr internalTool, const String& internalOutputId,
			const String& groupOutputId = String(), const String& displayName = String()) override;

		/**
		 * @brief 입력 컬렉션의 항목마다 내부 그래프를 실행한다.
		 * @param stopEvent 중지 요청을 전달하는 이벤트.
		 * @return 항목 결과를 모은 실행 결과.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;

		float estimateProgressWeight() const override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool equals(const PipelineTool* rhs) const override;

	protected:
		PipelineForEachToolGroup();
		bool saveDerivedGroupState(PipelineSerializedToolGroupState& state) const override;
		bool loadDerivedGroupState(const PipelineSerializedToolGroupState& state) override;
		bool saveDerivedGroupSchemaState(PipelineToolGroupSchemaState& state) const override;
		bool loadDerivedGroupSchemaState(const PipelineToolGroupSchemaState& state) override;

	private:
		friend class cereal::access;

		struct IterationBinding
		{
			PipelineToolNodeId ToolNodeId = InvalidPipelineToolNodeId;
			String TerminalId;

			bool valid() const { return InvalidPipelineToolNodeId != ToolNodeId && false == TerminalId.empty(); }
		};

		bool isValidIterationInputBinding(const IterationBinding& binding) const;
		bool isValidIterationOutputSource(const IterationBinding& binding) const;
		bool validateIterationInvariants() const;
		PipelineDataObjectPtr collectIterationOutputData() const;
		PipelineToolNodeId findToolNodeId(PipelineToolPtr internalTool) const;

		// state/schema/cereal 세 경로가 공유하는 바인딩 변환·검증 지점이다.
		void writeIterationBindings(std::vector<PipelineSerializedToolNodeTerminalState>& bindings,
			PipelineSerializedToolNodeTerminalState& outputSource) const;
		bool readIterationBindings(const std::vector<PipelineSerializedToolNodeTerminalState>& bindings,
			const PipelineSerializedToolNodeTerminalState& outputSource);

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		template <typename Archive>
		static void load_and_construct(Archive& archive,
			cereal::construct<PipelineForEachToolGroup>& construct, const uint version);

		std::vector<IterationBinding> m_iterationInputBindings;
		IterationBinding m_iterationOutputSource;
	};

	/**
	 * @brief PipelineForEachToolGroup을 생성하는 Factory.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineForEachToolGroupFactory : public PipelineToolFactory
	{
	public:
		using Self = PipelineForEachToolGroupFactory;
		using Pointer = PipelineForEachToolGroupFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineForEachToolGroupFactory);

	public:
		~PipelineForEachToolGroupFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

		/// Factory 는 **빈** group 을 만든다. 요구는 나중에 담기는 자식이 갖고, 판정은
		/// PipelineToolGroup::isAvailableUnderCurrentLicense() 가 한다. 여기서 항상
		/// true 인 것은 의도이며 선언 누락이 아니다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		PipelineForEachToolGroupFactory();
	};
}

rgRegisterSerializableClass(rg::PipelineForEachToolGroup, rg::PipelineToolGroup, 0);
