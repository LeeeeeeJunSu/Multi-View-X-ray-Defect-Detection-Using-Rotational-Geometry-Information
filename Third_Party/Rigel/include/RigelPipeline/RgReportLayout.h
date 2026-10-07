#pragma once
#include "RgReportNode.h"

namespace rg
{
	rgPointerDeclaration(ReportLayout);

	/**
	 * @brief 보고서 안에서 영상을 배치하는 방식이다.
	 * @ingroup Pipeline
	 */
	enum class ReportImagePlacement
	{
		Inline, ///< 영상을 원래 섹션 자리에 그대로 싣는다.
		GroupedAtEnd ///< 영상을 문서 끝 갤러리로 모으고 원 자리에는 참조 번호만 남긴다.
	};

	/**
	 * @brief 내용 트리의 노드 하나에 대한 레이아웃 지시이다.
	 *
	 * 노드는 내용 트리의 인덱스 경로 키로 지목한다(`ReportLayout::MakeNodeKey`).
	 *
	 * @warning **키 계약: 같은 구성, 같은 실행 범위를 전제한다.** 키는 위치 기반이므로 보고서
	 * 트리의 모양이 같아야 같은 노드를 가리킨다. Tool 을 넣거나 빼서 구성을 바꾸거나, Job 전체
	 * 실행과 특정 Tool 대상 실행처럼 **실행 범위가 다른 결과에 같은 템플릿을 씌우면** 지시가
	 * 다른 노드에 붙을 수 있다. 전제가 깨진 템플릿은 다시 만들어 저장한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API ReportNodeDirective
	{
		String Key; ///< 대상 노드의 인덱스 경로 키.
		bool Included = true; ///< false 이면 이 노드와 하위를 출력하지 않는다.
		int Order = -1; ///< 형제 사이의 정렬 값. 음수이면 원래 순서를 따른다.
		int ImageWidth = 0; ///< 영상 표시 폭(px). 0 이면 문서 기본값을 따른다.

		/**
		 * @brief 빈 지시를 만든다.
		 */
		ReportNodeDirective();

		/**
		 * @brief 지정한 키의 지시를 만든다.
		 * @param key 대상 노드 키.
		 */
		explicit ReportNodeDirective(const String& key);

	private:
		friend class cereal::access;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("key", Key),
				rgMakeNvp2("included", Included),
				rgMakeNvp2("order", Order),
				rgMakeNvp2("imageWidth", ImageWidth));
		}
	};

	/**
	 * @brief 보고서 레이아웃 템플릿이다.
	 *
	 * 내용 트리는 담지 않는다. 어떤 노드를 뺄지, 형제 순서를 어떻게 둘지, 영상을 어디에 배치할지
	 * 같은 **지시만** 보관하므로 저장했다가 다음 실행 결과에 다시 씌울 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportLayout : public Object
	{
	public:
		using Self = ReportLayout;
		using Pointer = ReportLayoutPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportLayout);

	public:
		/**
		 * @brief 인덱스 경로를 노드 키 문자열로 만든다.
		 * @details 위치 기반 키다. 전제와 한계는 ReportNodeDirective 의 키 계약을 따른다.
		 * @param indexPath 루트에서 내려오는 자식 인덱스 경로. 비어 있으면 루트이다.
		 * @return 마침표로 이어 붙인 키. 루트는 빈 문자열이다.
		 */
		static String MakeNodeKey(const std::vector<size_t>& indexPath);

		/**
		 * @brief 레이아웃을 소멸한다.
		 */
		~ReportLayout() override;

		/**
		 * @brief 영상 배치 방식을 반환한다.
		 * @return 영상 배치 방식. 기본값은 Inline 이다.
		 */
		ReportImagePlacement getImagePlacement() const;

		/**
		 * @brief 영상 배치 방식을 설정한다.
		 * @param placement 새 영상 배치 방식.
		 */
		void setImagePlacement(ReportImagePlacement placement);

		/**
		 * @brief 문서 기본 영상 표시 폭을 반환한다.
		 * @return 표시 폭(px). 0 이면 원본 크기를 쓴다.
		 */
		int getDefaultImageWidth() const;

		/**
		 * @brief 문서 기본 영상 표시 폭을 설정한다.
		 * @param width 표시 폭(px). 0 이면 원본 크기를 쓴다.
		 */
		void setDefaultImageWidth(int width);

		/**
		 * @brief 저장된 노드 지시 목록을 반환한다.
		 * @return 노드 지시 목록.
		 */
		const std::vector<ReportNodeDirective>& getDirectives() const;

		/**
		 * @brief 키로 노드 지시를 조회한다.
		 * @param key 대상 노드 키.
		 * @return 노드 지시. 없으면 nullptr 이다.
		 */
		const ReportNodeDirective* findDirective(const String& key) const;

		/**
		 * @brief 노드를 출력에 포함할지 확인한다.
		 * @param key 대상 노드 키.
		 * @return 포함하면 true 이다. 지시가 없으면 true 이다.
		 */
		bool isNodeIncluded(const String& key) const;

		/**
		 * @brief 노드를 출력에 포함할지 설정한다.
		 * @param key 대상 노드 키.
		 * @param included 포함 여부.
		 */
		void setNodeIncluded(const String& key, bool included);

		/**
		 * @brief 노드의 형제 정렬 값을 반환한다.
		 * @param key 대상 노드 키.
		 * @return 정렬 값. 지정이 없으면 -1 이다.
		 */
		int getNodeOrder(const String& key) const;

		/**
		 * @brief 노드의 형제 정렬 값을 설정한다.
		 * @param key 대상 노드 키.
		 * @param order 정렬 값. 음수이면 원래 순서를 따른다.
		 */
		void setNodeOrder(const String& key, int order);

		/**
		 * @brief 노드의 영상 표시 폭을 반환한다.
		 * @param key 대상 노드 키.
		 * @return 표시 폭(px). 지정이 없으면 0 이다.
		 */
		int getNodeImageWidth(const String& key) const;

		/**
		 * @brief 노드의 영상 표시 폭을 설정한다.
		 * @param key 대상 노드 키.
		 * @param width 표시 폭(px). 0 이면 문서 기본값을 따른다.
		 */
		void setNodeImageWidth(const String& key, int width);

		/**
		 * @brief 모든 노드 지시를 제거한다. 전역 옵션은 유지한다.
		 */
		void clearDirectives();

		/**
		 * @brief 같은 내용의 레이아웃을 복사한다.
		 * @return 복사된 레이아웃.
		 */
		ReportLayoutPtr copy() const;

		/**
		 * @brief 다른 레이아웃과 내용이 같은지 비교한다.
		 * @param rhs 비교할 레이아웃.
		 * @return 같으면 true 이다.
		 */
		bool equals(const ReportLayout* rhs) const;

		/**
		 * @brief 다른 레이아웃 포인터와 내용이 같은지 비교한다.
		 * @param rhs 비교할 레이아웃 포인터.
		 * @return 같으면 true 이다.
		 */
		bool equals(ReportLayoutPtr rhs) const { return equals(rhs.get()); }

		/**
		 * @brief 레이아웃 템플릿을 파일로 저장한다.
		 * @param fileName 저장할 파일 경로. 확장자로 archive 형식을 정한다.
		 * @return 저장에 성공하면 true 이다.
		 */
		bool save(const String& fileName) const;

		/**
		 * @brief 파일에서 레이아웃 템플릿을 읽는다.
		 * @param fileName 읽을 파일 경로.
		 * @return 읽기에 성공하면 true 이다.
		 */
		bool load(const String& fileName);

	protected:
		ReportLayout();

	private:
		ReportNodeDirective& directiveFor(const String& key);

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

	private:
		ReportImagePlacement m_imagePlacement;
		int m_defaultImageWidth;
		std::vector<ReportNodeDirective> m_directives;
	};
}

rgRegisterSerializableClass(rg::ReportLayout, rg::Object, 1);
