#pragma once
#include "RgPipelineGraphicDataObject.h"
#include "RgPipelineTerminal.h"
#include "RgPipelineToolNodeId.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelCore/RgSerialization.h"
#include <cereal/types/memory.hpp>
#include <cereal/types/vector.hpp>
#include <exception>
#include <string>

namespace rg
{
	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedAssetReference
	{
		String Key;
		String Type;
		String RelativePath;
		String Description;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("key", Key),
				rgMakeNvp2("type", Type),
				rgMakeNvp2("relativePath", RelativePath),
				rgMakeNvp2("description", Description));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializationContext
	{
		String PackageFolder;
		String AssetsFolder;
		String ObjectAssetFolder;
		String ToolAssetFolder;

		PipelineSerializationContext()
		{
		}

		PipelineSerializationContext(const String& packageFolder, const String& assetsFolder,
			const String& toolAssetFolder = String())
			: PackageFolder(packageFolder), AssetsFolder(assetsFolder),
			ObjectAssetFolder(toolAssetFolder), ToolAssetFolder(toolAssetFolder)
		{
		}
	};

	enum class PipelineParameterDiagnosticSeverity
	{
		Info,
		Warning,
		Fatal
	};

	struct RIGELPIPELINE_API PipelineParameterDiagnostic
	{
		PipelineParameterDiagnosticSeverity Severity = PipelineParameterDiagnosticSeverity::Info;
		String Message;
		String Section;
		String Key;
		String Path;

		PipelineParameterDiagnostic()
		{
		}

		PipelineParameterDiagnostic(PipelineParameterDiagnosticSeverity severity, const String& message,
			const String& section = String(), const String& key = String(), const String& path = String())
			: Severity(severity), Message(message), Section(section), Key(key), Path(path)
		{
		}
	};

	struct RIGELPIPELINE_API PipelineParameterOperationResult
	{
		std::vector<PipelineParameterDiagnostic> Diagnostics;

		bool succeeded() const;
		bool hasFatalDiagnostics() const;
		bool hasWarnings() const;
		void addDiagnostic(PipelineParameterDiagnosticSeverity severity, const String& message,
			const String& section = String(), const String& key = String(), const String& path = String());
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolExternalState
	{
		std::vector<PipelineSerializedAssetReference> Assets;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("assets", Assets));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineParameterVisibilityState
	{
		bool Configured = false;
		std::vector<String> DeployVisiblePaths;

		bool operator==(const PipelineParameterVisibilityState& rhs) const
		{
			return Configured == rhs.Configured && DeployVisiblePaths == rhs.DeployVisiblePaths;
		}
		bool operator!=(const PipelineParameterVisibilityState& rhs) const { return false == (*this == rhs); }

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("configured", Configured),
				rgMakeNvp2("deployVisiblePaths", DeployVisiblePaths));
		}
	};

	/**
	 * @brief Deploy(RuntimeTuning) 모드에서 bypass 편집을 허용하는지에 대한 Tool 상태다.
	 *
	 * 파라미터 deploy 가시성(PipelineParameterVisibilityState)과 같은 presence 마커 방식이다.
	 * Configured 가 false 면 Tool 이 생성자에서 정한 기본값을 따르고, 사용자가 한 번이라도 값을
	 * 지정하면 Configured 가 true 로 바뀌어 Editable 이 그대로 유효값이 된다. 이 구분 덕분에
	 * 저장된 Job 을 다시 열어도 "미지정"과 "명시적으로 false"가 구분된다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineBypassDeployState
	{
		bool Configured = false;
		bool Editable = false;

		bool operator==(const PipelineBypassDeployState& rhs) const
		{
			return Configured == rhs.Configured && Editable == rhs.Editable;
		}
		bool operator!=(const PipelineBypassDeployState& rhs) const { return false == (*this == rhs); }

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("configured", Configured),
				rgMakeNvp2("editable", Editable));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolCommonState
	{
		bool SharedDisplayEnabled;
		bool BypassEnabled;
		PipelineGraphicDataObjectPtr LocalInputRegions;
		ParameterGroup Parameters;
		PipelineSerializedToolExternalState ExternalState;
		PipelineParameterVisibilityState ParameterVisibility;
		PipelineBypassDeployState BypassDeploy;

		PipelineSerializedToolCommonState()
			: SharedDisplayEnabled(false), BypassEnabled(false)
		{
		}

		template <typename Archive>
		void save(Archive& archive) const
		{
			archive(
				rgMakeNvp2("sharedDisplayEnabled", SharedDisplayEnabled),
				rgMakeNvp2("bypassEnabled", BypassEnabled),
				rgMakeNvp2("localInputRegions", LocalInputRegions),
				rgMakeNvp2("parameters", Parameters),
				rgMakeNvp2("externalState", ExternalState),
				rgMakeNvp2("parameterVisibility", ParameterVisibility),
				rgMakeNvp2("bypassDeploy", BypassDeploy));
		}

		template <typename Archive>
		void load(Archive& archive)
		{
			archive(
				rgMakeNvp2("sharedDisplayEnabled", SharedDisplayEnabled),
				rgMakeNvp2("bypassEnabled", BypassEnabled),
				rgMakeNvp2("localInputRegions", LocalInputRegions),
				rgMakeNvp2("parameters", Parameters),
				rgMakeNvp2("externalState", ExternalState));
			try
			{
				archive(rgMakeNvp2("parameterVisibility", ParameterVisibility));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (parameterVisibility) not found") == std::string::npos)
					throw;
				ParameterVisibility = PipelineParameterVisibilityState();
			}
			// 하위 호환: 구 아카이브에는 bypassDeploy 가 없다. 부재면 Configured=false 로 두어
			// Tool 생성자 기본값이 그대로 살아 있게 한다.
			try
			{
				archive(rgMakeNvp2("bypassDeploy", BypassDeploy));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (bypassDeploy) not found") == std::string::npos)
					throw;
				BypassDeploy = PipelineBypassDeployState();
			}
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedConnectionState
	{
		PipelineToolNodeId SourceToolNodeId;
		String SourceOutputId;
		PipelineToolNodeId TargetToolNodeId;
		String TargetInputId;

		PipelineSerializedConnectionState()
			: SourceToolNodeId(InvalidPipelineToolNodeId), TargetToolNodeId(InvalidPipelineToolNodeId)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("sourceToolNodeId", SourceToolNodeId),
				rgMakeNvp2("sourceOutputId", SourceOutputId),
				rgMakeNvp2("targetToolNodeId", TargetToolNodeId),
				rgMakeNvp2("targetInputId", TargetInputId));
		}
	};

	struct PipelineSerializedToolGroupState;

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolState
	{
		PipelineToolNodeId NodeId;
		float ProgressWeight;
		String ToolTypeId;
		String ToolName;
		String ParameterScopeKey;
		PipelineSerializedToolCommonState ToolState;
		std::shared_ptr<PipelineSerializedToolGroupState> ToolGroupState;

		PipelineSerializedToolState()
			: NodeId(InvalidPipelineToolNodeId), ProgressWeight(1.0f)
		{
		}

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolGroupBoundaryMappingState
	{
		String GroupTerminalId;
		PipelineToolNodeId InternalToolNodeId;
		String InternalTerminalId;

		PipelineSerializedToolGroupBoundaryMappingState()
			: InternalToolNodeId(InvalidPipelineToolNodeId)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("groupTerminalId", GroupTerminalId),
				rgMakeNvp2("internalToolNodeId", InternalToolNodeId),
				rgMakeNvp2("internalTerminalId", InternalTerminalId));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolNodeTerminalState
	{
		PipelineToolNodeId ToolNodeId;
		String TerminalId;

		PipelineSerializedToolNodeTerminalState()
			: ToolNodeId(InvalidPipelineToolNodeId)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("toolNodeId", ToolNodeId),
				rgMakeNvp2("terminalId", TerminalId));
		}
	};

	struct PipelineToolGroupSchemaState;

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineToolSchemaState
	{
		PipelineToolNodeId NodeId;
		float ProgressWeight;
		String ToolTypeId;
		String ToolName;
		String ParameterScopeKey;
		std::shared_ptr<PipelineToolGroupSchemaState> ToolGroupState;
		PipelineParameterVisibilityState ParameterVisibility;
		PipelineBypassDeployState BypassDeploy;

		PipelineToolSchemaState()
			: NodeId(InvalidPipelineToolNodeId), ProgressWeight(1.0f)
		{
		}

		template <typename Archive>
		void save(Archive& archive) const;

		template <typename Archive>
		void load(Archive& archive);
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineToolGroupSchemaState
	{
		int Version;
		std::vector<PipelineTerminalDescriptor> InputTerminalDescriptors;
		std::vector<PipelineToolSchemaState> Tools;
		std::vector<PipelineSerializedConnectionState> Connections;
		std::vector<PipelineSerializedToolGroupBoundaryMappingState> InputMappings;
		std::vector<PipelineSerializedToolGroupBoundaryMappingState> OutputMappings;
		std::vector<PipelineTerminalDescriptor> OutputTerminalDescriptors;
		std::vector<PipelineSerializedToolNodeTerminalState> IterationInputBindings;
		PipelineSerializedToolNodeTerminalState IterationOutputSource;

		PipelineToolGroupSchemaState()
			: Version(1)
		{
		}

		template <typename Archive>
		void save(Archive& archive) const
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("inputTerminalDescriptors", InputTerminalDescriptors),
				rgMakeNvp2("outputTerminalDescriptors", OutputTerminalDescriptors),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections),
				rgMakeNvp2("inputMappings", InputMappings),
				rgMakeNvp2("outputMappings", OutputMappings),
				rgMakeNvp2("iterationInputBindings", IterationInputBindings),
				rgMakeNvp2("iterationOutputSource", IterationOutputSource));
		}

		template <typename Archive>
		void load(Archive& archive)
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("inputTerminalDescriptors", InputTerminalDescriptors),
				rgMakeNvp2("outputTerminalDescriptors", OutputTerminalDescriptors),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections),
				rgMakeNvp2("inputMappings", InputMappings),
				rgMakeNvp2("outputMappings", OutputMappings));
			// 하위 호환: 구 schema 아카이브에는 iteration 바인딩 필드가 없다.
			try
			{
				archive(
					rgMakeNvp2("iterationInputBindings", IterationInputBindings),
					rgMakeNvp2("iterationOutputSource", IterationOutputSource));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (iterationInputBindings) not found") == std::string::npos
					&& message.find("provided NVP (iterationOutputSource) not found") == std::string::npos)
				{
					throw;
				}
				IterationInputBindings.clear();
				IterationOutputSource = PipelineSerializedToolNodeTerminalState();
			}
		}
	};

	template <typename Archive>
	void PipelineToolSchemaState::save(Archive& archive) const
	{
		archive(
			rgMakeNvp2("nodeId", NodeId),
			rgMakeNvp2("progressWeight", ProgressWeight),
			rgMakeNvp2("toolTypeId", ToolTypeId),
			rgMakeNvp2("toolName", ToolName),
			rgMakeNvp2("parameterScopeKey", ParameterScopeKey),
			rgMakeNvp2("toolGroupState", ToolGroupState),
			rgMakeNvp2("parameterVisibility", ParameterVisibility),
			rgMakeNvp2("bypassDeploy", BypassDeploy));
	}

	template <typename Archive>
	void PipelineToolSchemaState::load(Archive& archive)
	{
		archive(
			rgMakeNvp2("nodeId", NodeId),
			rgMakeNvp2("progressWeight", ProgressWeight),
			rgMakeNvp2("toolTypeId", ToolTypeId),
			rgMakeNvp2("toolName", ToolName),
			rgMakeNvp2("parameterScopeKey", ParameterScopeKey),
			rgMakeNvp2("toolGroupState", ToolGroupState));
		try
		{
			archive(rgMakeNvp2("parameterVisibility", ParameterVisibility));
		}
		catch (const std::exception& ex)
		{
			const std::string message = ex.what();
			if (message.find("provided NVP (parameterVisibility) not found") == std::string::npos)
				throw;
			ParameterVisibility = PipelineParameterVisibilityState();
		}
		// 하위 호환: 구 스키마에는 bypassDeploy 가 없다(부재면 Tool 기본값 유지).
		try
		{
			archive(rgMakeNvp2("bypassDeploy", BypassDeploy));
		}
		catch (const std::exception& ex)
		{
			const std::string message = ex.what();
			if (message.find("provided NVP (bypassDeploy) not found") == std::string::npos)
				throw;
			BypassDeploy = PipelineBypassDeployState();
		}
	}

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedToolGroupState
	{
		int Version;
		std::vector<PipelineTerminalDescriptor> InputTerminalDescriptors;
		std::vector<PipelineTerminalDescriptor> OutputTerminalDescriptors;
		std::vector<PipelineSerializedToolState> Tools;
		std::vector<PipelineSerializedConnectionState> Connections;
		std::vector<PipelineSerializedToolGroupBoundaryMappingState> InputMappings;
		std::vector<PipelineSerializedToolGroupBoundaryMappingState> OutputMappings;
		std::vector<PipelineSerializedToolNodeTerminalState> IterationInputBindings;
		PipelineSerializedToolNodeTerminalState IterationOutputSource;

		PipelineSerializedToolGroupState()
			: Version(1)
		{
		}

		template <typename Archive>
		void save(Archive& archive) const
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("inputTerminalDescriptors", InputTerminalDescriptors),
				rgMakeNvp2("outputTerminalDescriptors", OutputTerminalDescriptors),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections),
				rgMakeNvp2("inputMappings", InputMappings),
				rgMakeNvp2("outputMappings", OutputMappings),
				rgMakeNvp2("iterationInputBindings", IterationInputBindings),
				rgMakeNvp2("iterationOutputSource", IterationOutputSource));
		}

		template <typename Archive>
		void load(Archive& archive)
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("inputTerminalDescriptors", InputTerminalDescriptors),
				rgMakeNvp2("outputTerminalDescriptors", OutputTerminalDescriptors),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections),
				rgMakeNvp2("inputMappings", InputMappings),
				rgMakeNvp2("outputMappings", OutputMappings));
			// 하위 호환: 구 아카이브에는 iteration 바인딩 필드가 없다.
			try
			{
				archive(
					rgMakeNvp2("iterationInputBindings", IterationInputBindings),
					rgMakeNvp2("iterationOutputSource", IterationOutputSource));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (iterationInputBindings) not found") == std::string::npos
					&& message.find("provided NVP (iterationOutputSource) not found") == std::string::npos)
				{
					throw;
				}
				IterationInputBindings.clear();
				IterationOutputSource = PipelineSerializedToolNodeTerminalState();
			}
		}
	};

	template <typename Archive>
	void PipelineSerializedToolState::save(Archive& archive, const uint version) const
	{
		UNREFERENCED_PARAMETER(version);
		archive(
			rgMakeNvp2("nodeId", NodeId),
			rgMakeNvp2("progressWeight", ProgressWeight),
			rgMakeNvp2("toolTypeId", ToolTypeId),
			rgMakeNvp2("toolName", ToolName),
			rgMakeNvp2("toolState", ToolState),
			rgMakeNvp2("toolGroupState", ToolGroupState),
			rgMakeNvp2("parameterScopeKey", ParameterScopeKey));
	}

	template <typename Archive>
	void PipelineSerializedToolState::load(Archive& archive, const uint version)
	{
		UNREFERENCED_PARAMETER(version);
		archive(
			rgMakeNvp2("nodeId", NodeId),
			rgMakeNvp2("progressWeight", ProgressWeight),
			rgMakeNvp2("toolTypeId", ToolTypeId),
			rgMakeNvp2("toolName", ToolName),
			rgMakeNvp2("toolState", ToolState),
			rgMakeNvp2("toolGroupState", ToolGroupState));
		try
		{
			archive(rgMakeNvp2("parameterScopeKey", ParameterScopeKey));
		}
		catch (...)
		{
			ParameterScopeKey = String();
		}
	}

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineSerializedJobState
	{
		String Name;
		int ImageIntensityParameterDomain;
		std::vector<PipelineSerializedToolState> Tools;
		std::vector<PipelineSerializedConnectionState> Connections;

		PipelineSerializedJobState()
			: ImageIntensityParameterDomain(0)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("name", Name),
				rgMakeNvp2("imageIntensityParameterDomain", ImageIntensityParameterDomain),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineJobSchemaState
	{
		uint32_t Version;
		String Name;
		int ImageIntensityParameterDomain;
		std::vector<PipelineToolSchemaState> Tools;
		std::vector<PipelineSerializedConnectionState> Connections;

		PipelineJobSchemaState()
			: Version(1), ImageIntensityParameterDomain(0)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("name", Name),
				rgMakeNvp2("imageIntensityParameterDomain", ImageIntensityParameterDomain),
				rgMakeNvp2("tools", Tools),
				rgMakeNvp2("connections", Connections));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipeJobSchemaState
	{
		String JobKindId;
		String SchemaFolder;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("jobKindId", JobKindId),
				rgMakeNvp2("schemaFolder", SchemaFolder));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipeSchemaState
	{
		uint32_t Version;
		String Name;
		std::vector<PipelineRecipeJobSchemaState> Jobs;

		PipelineRecipeSchemaState()
			: Version(1)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("name", Name),
				rgMakeNvp2("jobs", Jobs));
		}
	};
}
