#pragma once

#include "RgVisionStudioApplication.h"

#include <cstdint>
#include <vector>

namespace rg
{
	namespace rvs
	{
		struct RIGELVISIONSTUDIO_API StudioInputSourceCandidate
		{
			String Id;
			String DisplayName;
			String Description;
			std::vector<PipelineImageIntensityParameterDomain> SupportedIntensityDomains;
			bool ExistingOnly = false;
		};

		struct RIGELVISIONSTUDIO_API StudioToolPaletteToolCandidate
		{
			StudioToolPaletteToolCandidate();
			StudioToolPaletteToolCandidate(const StudioToolPaletteToolCandidate& other);
			StudioToolPaletteToolCandidate(StudioToolPaletteToolCandidate&& other) noexcept;
			StudioToolPaletteToolCandidate& operator=(const StudioToolPaletteToolCandidate& other);
			StudioToolPaletteToolCandidate& operator=(StudioToolPaletteToolCandidate&& other) noexcept;
			~StudioToolPaletteToolCandidate();

			String Id;
			String DisplayName;
			String Category;
		};

		struct RIGELVISIONSTUDIO_API StudioLinearConnectionPolicyCandidate
		{
			String StableKey;
			String OutputTerminalId;
			String OutputTerminalDisplayName;
			String InputTerminalId;
			String InputTerminalDisplayName;
			String DataType;
			std::vector<String> SupportingToolTypeIds;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationFileFingerprint
		{
			bool Exists = false;
			uint64_t Size = 0;
			uint64_t LastWriteTime = 0;
			uint64_t ContentHash = 0;

			bool operator==(const StudioJobTemplateConfigurationFileFingerprint& other) const;
			bool operator!=(const StudioJobTemplateConfigurationFileFingerprint& other) const;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationEditorOpenResult
		{
			StudioJobTemplateConfiguration Configuration;
			String Path;
			StudioJobTemplateConfigurationFileFingerprint Fingerprint;
			std::vector<StudioToolPaletteToolCandidate> ToolPaletteCandidates;
			std::vector<StudioInputSourceCandidate> InputSourceCandidates;
			std::vector<StudioInputSourceCandidate> ExistingOnlyInputSourceCandidates;
			std::vector<String> DiscoveryWarnings;
			std::vector<String> Warnings;
			String Diagnostic;
			bool Succeeded = false;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationEditorSaveResult
		{
			StudioJobTemplateConfigurationFileFingerprint Fingerprint;
			String Diagnostic;
			std::vector<String> Warnings;
			bool Succeeded = false;
			bool Conflict = false;
			bool FingerprintAvailable = false;
			bool ReopenRequired = false;
		};

		rgPointerDeclaration(StudioJobTemplateConfigurationEditorSession);

		class RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationEditorSession : public Object
		{
		public:
			using Self = StudioJobTemplateConfigurationEditorSession;
			using Pointer = StudioJobTemplateConfigurationEditorSessionPtr;

			rgClassNameMacro(StudioJobTemplateConfigurationEditorSession);

			static Pointer New(
				const String& activePath,
				PipelineToolRegistryPtr registry);

			~StudioJobTemplateConfigurationEditorSession() override;

			const String& getActivePath() const;
			PipelineToolRegistryPtr getRegistry() const;
			/** @brief ToolPalette 후보가 ToolGroup factory에서 발견되었는지 반환한다. @param toolTypeId 후보 ID. @return ToolGroup이면 true. @ingroup Pipeline */
			bool isToolGroupCandidate(const String& toolTypeId) const;

			StudioJobTemplateConfigurationEditorOpenResult open();
			StudioTemplateCatalogBuildResult validate(
				const StudioJobTemplateConfiguration& configuration) const;
			std::vector<StudioLinearConnectionPolicyCandidate>
				getLinearConnectionPolicyCandidates(
					const StudioJobTemplateDefinition& definition) const;
			StudioJobTemplateConfigurationEditorSaveResult save(
				const StudioJobTemplateConfiguration& configuration,
				const StudioJobTemplateConfigurationFileFingerprint& expectedFingerprint);

		protected:
			StudioJobTemplateConfigurationEditorSession(
				const String& activePath,
				PipelineToolRegistryPtr registry);

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};

		RIGELVISIONSTUDIO_API bool CanEditStudioJobTemplateConfiguration(StudioMode mode);
		RIGELVISIONSTUDIO_API bool CanEditStudioJobTemplateConfiguration(const StudioOptions& options);

		/** @brief 검증된 JobTemplate catalog의 런타임 반영 결과입니다. @ingroup Pipeline */
		enum class StudioJobTemplateCatalogApplyStatus
		{
			/// 실행 중인 Studio에 즉시 반영되었습니다.
			LiveApplied,
			/// 저장은 완료되었지만 반영하려면 재시작해야 합니다.
			RestartRequired
		};

		/** @brief 검증된 JobTemplate catalog의 런타임 반영 상태와 진단입니다. @ingroup Pipeline */
		struct RIGELVISIONSTUDIO_API StudioJobTemplateCatalogApplyResult
		{
			/// 런타임 반영 상태입니다.
			StudioJobTemplateCatalogApplyStatus Status =
				StudioJobTemplateCatalogApplyStatus::RestartRequired;
			/// 사용자에게 표시할 반영 진단입니다.
			String Diagnostic;
		};

		rgPointerDeclaration(StudioJobTemplateConfigurationHostState);

		/**
		 * @brief JobTemplate 구성 파일과 실행 중인 Studio catalog의 반영 상태를 관리합니다.
		 * @details 현재 런타임 catalog를 편집 기준선으로 유지하고, 검증된 palette 전용 변경만
		 * 실행 중인 Studio에 반영합니다. 기준선이 달라졌거나 즉시 반영할 수 없는 변경은
		 * 재시작 필요 상태로 기록합니다.
		 * @note 재시작 필요 상태는 한 번 설정되면 이 객체의 수명 동안 해제되지 않습니다.
		 * @ingroup Pipeline
		 */
		class RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationHostState : public Object
		{
		public:
			using Self = StudioJobTemplateConfigurationHostState;
			using Pointer = StudioJobTemplateConfigurationHostStatePtr;

			rgClassNameMacro(StudioJobTemplateConfigurationHostState);

			/**
			 * @brief JobTemplate 구성의 호스트 상태를 생성합니다.
			 * @param activePath 활성 구성 파일 경로입니다. 빈 경로도 허용됩니다.
			 * @param registry 구성 검증에 사용하는 Pipeline Tool registry입니다.
			 * @param runtimeCatalog 현재 실행 중인 Studio catalog입니다.
			 * @return 생성된 호스트 상태입니다.
			 * @note 비어 있지 않은 activePath는 절대 경로로 보관됩니다.
			 */
			static Pointer New(
				const String& activePath,
				PipelineToolRegistryPtr registry,
				std::shared_ptr<const StudioTemplateCatalog> runtimeCatalog);

			/** @brief JobTemplate 구성의 호스트 상태를 소멸합니다. */
			~StudioJobTemplateConfigurationHostState() override;

			/**
			 * @brief 활성 JobTemplate 구성 파일 경로를 반환합니다.
			 * @return 생성 시 확정된 구성 파일 경로입니다. 경로를 지정하지 않았으면 빈 문자열입니다.
			 * @note 반환 참조는 이 객체가 살아 있고 경로가 변경되지 않는 동안 유효합니다.
			 */
			const String& getActivePath() const;

			/**
			 * @brief 구성 검증에 사용하는 Pipeline Tool registry를 반환합니다.
			 * @return 생성 시 전달된 registry입니다.
			 */
			PipelineToolRegistryPtr getRegistry() const;

			/**
			 * @brief 현재 실행 중인 Studio catalog 기준선을 반환합니다.
			 * @return 현재 런타임 catalog의 읽기 전용 shared pointer입니다.
			 * @note 즉시 반영에 성공하면 반환 포인터가 새 catalog로 교체됩니다.
			 */
			std::shared_ptr<const StudioTemplateCatalog> getRuntimeCatalog() const;

			/**
			 * @brief 저장된 구성을 적용하려면 Studio 재시작이 필요한지 반환합니다.
			 * @return 재시작이 필요하면 true입니다.
			 */
			bool isRestartRequired() const;

			/**
			 * @brief Studio 재시작 필요 상태를 설정합니다.
			 * @note 이미 설정된 상태를 해제하지 않는 sticky 동작입니다.
			 */
			void markRestartRequired();

			/**
			 * @brief 검증된 catalog가 palette 전용 변경이면 실행 중인 Studio에 즉시 반영합니다.
			 * @param expectedCatalog 편집을 시작할 때 기준으로 삼은 런타임 catalog입니다.
			 * @param replacementCatalog 저장 전에 검증을 마친 새 catalog입니다.
			 * @param controller 동일한 런타임 catalog를 사용하는 Studio application controller입니다.
			 * @return 즉시 반영 상태와 사용자 표시용 진단입니다. 기준선 불일치 또는 palette 이외의
			 * 변경은 RestartRequired를 반환합니다.
			 * @note expectedCatalog는 호스트와 controller가 현재 사용하는 catalog 포인터와 모두
			 * 같아야 합니다. 반영 실패는 재시작 필요 상태를 설정하며, 성공해도 기존의 재시작 필요
			 * 상태를 해제하지 않습니다.
			 * @ingroup Pipeline
			 */
			StudioJobTemplateCatalogApplyResult applyValidatedCatalog(
				std::shared_ptr<const StudioTemplateCatalog> expectedCatalog,
				std::shared_ptr<const StudioTemplateCatalog> replacementCatalog,
				StudioApplicationControllerPtr controller);

		protected:
			/**
			 * @brief 파생 형식에서 JobTemplate 구성의 호스트 상태를 초기화합니다.
			 * @param activePath 활성 구성 파일 경로입니다. 빈 경로도 허용됩니다.
			 * @param registry 구성 검증에 사용하는 Pipeline Tool registry입니다.
			 * @param runtimeCatalog 현재 실행 중인 Studio catalog입니다.
			 * @note 일반 호출자는 New()를 사용합니다. 비어 있지 않은 activePath는 절대 경로로
			 * 보관됩니다.
			 */
			StudioJobTemplateConfigurationHostState(
				const String& activePath,
				PipelineToolRegistryPtr registry,
				std::shared_ptr<const StudioTemplateCatalog> runtimeCatalog);

		private:
			String m_activePath;
			PipelineToolRegistryPtr m_registry;
			std::shared_ptr<const StudioTemplateCatalog> m_runtimeCatalog;
			bool m_restartRequired = false;
		};
	}
}
