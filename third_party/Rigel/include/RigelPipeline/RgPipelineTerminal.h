#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgSerialization.h"
#include <cereal/types/vector.hpp>
#include <cstdint>
#include <exception>
#include <memory>
#include <string>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineTerminal);
	rgPointerDeclaration(PipelineTool);

	/**
	 * @brief 출력 영상의 intensity metadata를 어떻게 결정할지 지정한다.
	 */
	enum class PipelineImageIntensityMetadataBehavior
	{
		UnknownOutput, ///< 출력 범위를 알 수 없으므로 metadata를 확정하지 않는다.
		PreserveInput, ///< 입력 영상의 intensity metadata를 출력으로 그대로 전달한다.
		RecomputeOutput, ///< 출력 영상 픽셀에서 intensity 범위를 다시 계산한다.
		SetFromParameters ///< 도구 파라미터 값으로 알려진 출력 범위를 설정한다.
	};

	/**
	 * @brief PipelineTool의 입력 또는 출력 터미널 구성을 설명한다.
	 *
	 * PipelineTerminalDescriptor는 터미널의 ID, 표시 이름, 결과 데이터 경로, 데이터 타입,
	 * 필수 여부와 연결 가능 여부를 하나로 묶는다. Job은 descriptor의 dataType과 connectable 값을
	 * 사용해 연결을 검증하고, UI는 displayName/path/description을 사용해 터미널을 표시한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineTerminalDescriptor
	{
	public:
		/**
		 * @brief 빈 터미널 설명자를 생성한다.
		 */
		PipelineTerminalDescriptor();

		/**
		 * @brief 터미널 설명자를 생성한다.
		 * @param id Tool 내부에서 터미널을 찾는 식별자.
		 * @param displayName UI에 표시할 터미널 이름.
		 * @param path 실행 결과에서 데이터를 찾는 경로.
		 * @param dataType 연결 호환성 판단에 사용할 데이터 타입 문자열.
		 * @param required 실행에 필수인 입력인지 여부.
		 * @param connectable 다른 터미널과 연결 가능한지 여부.
		 * @param description 터미널에 대한 선택적 설명.
		 */
		PipelineTerminalDescriptor(const String& id, const String& displayName, const String& path,
			const String& dataType, bool required, bool connectable, const String& description = String());

		/**
		 * @brief 터미널 식별자를 반환한다.
		 * @return Tool 내부 터미널 ID.
		 */
		const String& getId() const;

		/**
		 * @brief 터미널 표시 이름을 반환한다.
		 * @return UI 표시 이름.
		 */
		const String& getDisplayName() const;

		/**
		 * @brief 터미널 설명을 반환한다.
		 * @return 설명 문자열.
		 */
		const String& getDescription() const;

		/**
		 * @brief 실행 결과에서 연결된 데이터를 조회할 경로를 반환한다.
		 * @return 데이터 경로.
		 */
		const String& getPath() const;

		/**
		 * @brief 터미널 데이터 타입 문자열을 반환한다.
		 * @return 연결 호환성 판단에 사용하는 데이터 타입. 복수 허용 터미널에서는 대표(primary) 타입이다.
		 */
		const String& getDataType() const;

		/**
		 * @brief 이 터미널이 허용하는 데이터 타입 목록을 반환한다.
		 * @details 명시적으로 설정되지 않았으면 대표 데이터 타입 하나만 담은 목록을 반환한다.
		 * 원소가 빈 문자열이면 모든 타입을 허용하는 와일드카드로 취급한다.
		 * @return 허용 데이터 타입 목록.
		 */
		std::vector<String> getAcceptedDataTypes() const;

		/**
		 * @brief 이 터미널이 허용하는 데이터 타입 목록을 설정한다.
		 * @details 대표 데이터 타입(getDataType)은 변경하지 않는다. 빈 목록을 지정하면
		 * 대표 데이터 타입만 허용하는 기본 동작으로 되돌아간다.
		 * @param dataTypes 허용할 데이터 타입 목록.
		 */
		void setAcceptedDataTypes(const std::vector<String>& dataTypes);

		/**
		 * @brief 입력 데이터가 실행에 필수인지 확인한다.
		 * @return 필수 입력이면 true이다.
		 */
		bool isRequired() const;

		/**
		 * @brief 다른 터미널과 연결 가능한지 확인한다.
		 * @return 연결 가능하면 true이다.
		 */
		bool isConnectable() const;

		/**
		 * @brief 출력 영상 intensity metadata 처리 방식을 반환한다.
		 * @return metadata 처리 정책.
		 */
		PipelineImageIntensityMetadataBehavior getImageIntensityMetadataBehavior() const;

		/**
		 * @brief 출력 영상 intensity metadata 처리 방식을 설정한다.
		 * @param behavior 새 metadata 처리 정책.
		 */
		void setImageIntensityMetadataBehavior(PipelineImageIntensityMetadataBehavior behavior);

	private:
		friend class cereal::access;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			int behavior = static_cast<int>(m_imageIntensityMetadataBehavior);
			archive(
				rgMakeNvp2("id", m_id),
				rgMakeNvp2("displayName", m_displayName),
				rgMakeNvp2("description", m_description),
				rgMakeNvp2("path", m_path),
				rgMakeNvp2("dataType", m_dataType),
				rgMakeNvp2("required", m_required),
				rgMakeNvp2("connectable", m_connectable),
				rgMakeNvp2("imageIntensityMetadataBehavior", behavior));
			m_imageIntensityMetadataBehavior = static_cast<PipelineImageIntensityMetadataBehavior>(behavior);
			// 하위 호환: 구 아카이브에는 acceptedDataTypes가 없으므로 누락을 흡수한다.
			try
			{
				archive(rgMakeNvp2("acceptedDataTypes", m_acceptedDataTypes));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (acceptedDataTypes) not found") == std::string::npos)
					throw;
				m_acceptedDataTypes.clear();
			}
		}

		String m_id;
		String m_displayName;
		String m_description;
		String m_path;
		String m_dataType;
		bool m_required;
		bool m_connectable;
		PipelineImageIntensityMetadataBehavior m_imageIntensityMetadataBehavior;
		std::vector<String> m_acceptedDataTypes;
	};

	/**
	 * @brief 출력 터미널을 입력 터미널의 source로 연결할 수 있는 데이터 타입인지 판정한다.
	 * @details source 대표 타입이 비었거나, target 허용 집합이 비었거나 와일드카드를 포함하거나,
	 * source 대표 타입이 target 허용 집합에 포함되면 호환으로 본다.
	 * @param target 입력 터미널 설명자.
	 * @param source 출력 터미널 설명자.
	 * @return 연결 가능한 데이터 타입 조합이면 true이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API bool ArePipelineTerminalDataTypesCompatibleForConnection(
		const PipelineTerminalDescriptor& target, const PipelineTerminalDescriptor& source);

	/**
	 * @brief PipelineTool의 입력/출력 단자와 연결 상태, 데이터 payload를 관리한다.
	 *
	 * PipelineTerminal은 descriptor로 정의된 터미널에 실제 PipelineDataObject를 보관하고,
	 * 입력 터미널이 어떤 출력 터미널을 source로 삼는지 추적한다. 연결 또는 데이터가 바뀔 때마다
	 * revision을 증가시켜 PipelineTool의 입력 변경 감지와 캐시 무효화 판단에 사용된다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineTerminal : public Object, public std::enable_shared_from_this<PipelineTerminal>
	{
	public:
		using Self = PipelineTerminal;
		using Pointer = PipelineTerminalPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineTerminal);

	public:
		/**
		 * @brief 파이프라인 터미널을 소멸한다.
		 */
		~PipelineTerminal() override;

		/**
		 * @brief 터미널 설명자를 반환한다.
		 * @return 현재 터미널 설명자.
		 */
		const PipelineTerminalDescriptor& getDescriptor() const;

		/**
		 * @brief 터미널 설명자를 설정한다.
		 * @param descriptor 새 터미널 설명자.
		 */
		void setDescriptor(const PipelineTerminalDescriptor& descriptor);

		/**
		 * @brief 터미널에 보관된 데이터 객체를 반환한다.
		 * @return 현재 데이터 객체. 없으면 nullptr이다.
		 */
		PipelineDataObjectPtr getData() const;

		/**
		 * @brief 터미널 데이터 객체를 설정한다.
		 * @param data 터미널에 보관할 데이터 객체.
		 */
		void setData(PipelineDataObjectPtr data);

		/**
		 * @brief 터미널 설명자와 데이터를 복사한 새 터미널을 만든다.
		 * @return 복사된 터미널.
		 */
		PipelineTerminalPtr copy() const;

		/**
		 * @brief 다른 터미널의 설명자와 데이터를 현재 터미널에 복사한다.
		 * @param rhs 복사할 원본 터미널.
		 */
		void copyFrom(const PipelineTerminal* rhs);

		/**
		 * @brief 지정한 출력 터미널을 이 입력 터미널의 source로 연결할 수 있는지 검사한다.
		 * @param source 연결 후보 출력 터미널.
		 * @return 연결 가능하면 true이다.
		 */
		bool canConnectFrom(PipelineTerminalPtr source) const;

		/**
		 * @brief 지정한 출력 터미널을 이 입력 터미널의 source로 연결한다.
		 * @param source 연결할 출력 터미널.
		 * @return 연결에 성공하면 true이다.
		 */
		bool connectSource(PipelineTerminalPtr source);

		/**
		 * @brief 현재 source 연결을 해제한다.
		 */
		void disconnectSource();

		/**
		 * @brief 현재 입력 터미널에 연결된 source 출력 터미널을 반환한다.
		 * @return source 터미널. 연결되지 않았으면 nullptr이다.
		 */
		PipelineTerminalPtr getSource() const;

		/**
		 * @brief 이 출력 터미널을 source로 사용하는 대상 입력 터미널 목록을 반환한다.
		 * @return 연결된 대상 터미널 목록.
		 */
		std::vector<PipelineTerminalPtr> getTargetTerminals() const;

		/**
		 * @brief 연결 상태 revision을 반환한다.
		 * @return 연결 변경 때 증가하는 revision 값.
		 */
		uint64_t getConnectionRevision() const;

		/**
		 * @brief 데이터 revision을 반환한다.
		 * @return 데이터 변경 때 증가하는 revision 값.
		 */
		uint64_t getDataRevision() const;

		/**
		 * @brief 이 터미널을 소유한 Tool을 설정한다.
		 * @param ownerTool 터미널 소유 Tool.
		 */
		void setOwnerTool(PipelineToolPtr ownerTool);

		/**
		 * @brief 이 터미널을 소유한 Tool을 반환한다.
		 * @return 소유 Tool. 설정되지 않았거나 만료되었으면 nullptr이다.
		 */
		PipelineToolPtr getOwnerTool() const;

		/**
		 * @brief 현재 터미널에 보관된 데이터의 실제 shape를 반환한다.
		 * @details 데이터 객체의 describeShape()에 위임하는 무상태 query이며, 진행률 pre-pass의
		 * 앵커(소스/직접 주입 입력)에서 사용한다. 데이터가 없으면 Known=false를 반환한다.
		 * @return 데이터 shape descriptor.
		 */
		PipelineShapeDescriptor describeDataShape() const;

		/**
		 * @brief 진행률 pre-pass가 전파한 추정 shape를 반환한다.
		 * @details copy/serialization 대상이 아닌 휘발 상태이며, 각 pre-pass 시작 시 clear된다.
		 * @return 추정 shape descriptor. 설정되지 않았으면 Known=false이다.
		 */
		const PipelineShapeDescriptor& getEstimatedShape() const;

		/**
		 * @brief 진행률 pre-pass의 추정 shape를 설정한다.
		 * @param shape 출력 터미널에 기록할 추정 shape.
		 */
		void setEstimatedShape(const PipelineShapeDescriptor& shape);

		/**
		 * @brief 추정 shape를 초기화한다.
		 */
		void clearEstimatedShape();

	protected:
		PipelineTerminal();

	private:
		void addTargetTerminal(PipelineTerminalPtr targetTerminal);
		void removeTargetTerminal(PipelineTerminalPtr targetTerminal);
		static uint64_t nextRevision();

	private:
		PipelineTerminalDescriptor m_descriptor;
		PipelineDataObjectPtr m_data;
		PipelineToolWeakPtr m_ownerTool;
		PipelineTerminalWeakPtr m_source;
		std::vector<PipelineTerminalWeakPtr> m_targetTerminals;
		uint64_t m_connectionRevision;
		uint64_t m_dataRevision;
		PipelineShapeDescriptor m_estimatedShape; // transient: copy/serialize 대상 아님
	};
}
