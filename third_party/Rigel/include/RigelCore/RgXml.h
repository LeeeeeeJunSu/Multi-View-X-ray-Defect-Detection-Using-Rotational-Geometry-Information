///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgXml.h
///
/// @brief	Rigel 프레임워크 전반에서 사용하는 경량 XML 문서/노드 래퍼.
///
/// 이 래퍼는 내부에서 사용하는 XML 백엔드를 완전히 숨긴다. 이 파일을 사용하는 쪽은
/// 백엔드 헤더를 포함할 필요가 없다. 메모리를 소유하는 것은 @c rg::XmlDocument 뿐이며,
/// 모든 @c rg::XmlNode 는 자신이 나온 문서의 메모리를 가리키는 비소유 핸들이다.

#pragma once
#include "RgString.h"
#include "RgRGB.hpp"
#include <vector>


namespace pugi
{
	struct xml_node_struct;
	class xml_document;
}


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	@c rg::XmlDocument 안의 요소 노드 하나를 가리키는 핸들.
	///
	/// @c XmlNode 는 아무것도 소유하지 않는다. 자신을 만들어 낸 @c XmlDocument 의 메모리
	/// 안에 있는 노드를 가리킬 뿐이다. 따라서
	/// - 소유 문서가 파괴되거나, 다시 파싱(@c XmlDocument::parse)되거나,
	///   다시 로딩(@c XmlDocument::load)되면 노드 핸들은 무효한 주소를 가리키게 된다.
	/// - 노드 핸들의 복사는 값싸며, 내부 XML 을 복사하지 않는다.
	///
	/// 기본 생성한 핸들과 조회에 실패해 반환된 모든 핸들은 @em 무효 하다. 무효한 핸들은
	/// 절대 크래시를 일으키지 않는다. 읽기 접근자는 넘겨받은 기본값을 그대로 돌려주고
	/// 변경 함수는 @c false (또는 또 다른 무효한 핸들)를 돌려주므로, 아래처럼 중간 검사
	/// 없이 이어 쓰는 null 전파 체인을 안전하게 작성할 수 있다.
	/// @code
	/// rg::String v = doc.root().child(L"A").child(L"B").attr(L"key", L"default");
	/// @endcode
	///
	/// @note	@c children() 과 @c numChildren() 은 @em 요소 자식만 센다.
	///			텍스트, CDATA, 주석, 처리 명령 자식은 무시한다.
	class RIGELCORE_API XmlNode
	{
	public:
		/// @brief	무효한 노드 핸들을 만든다.
		XmlNode();

		/// @brief	이 핸들이 실제로 존재하는 노드를 가리키는지 알려준다.
		/// @return	사용할 수 있는 핸들이면 @c true.
		bool valid() const;

		/// @brief	@c valid() 와 같으며, 불리언 문맥에서 쓸 수 있다.
		explicit operator bool() const;

		/// @brief	요소 이름을 얻는다.
		/// @return	요소 이름. 핸들이 무효하면 빈 문자열.
		String name() const;

		/// @brief	이 요소의 텍스트 내용을 얻는다.
		/// @return	텍스트 내용. 없으면 빈 문자열.
		String text() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	이 요소의 텍스트 내용을 교체한다.
		///
		/// @param	text	새 텍스트 내용.
		///
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool setText(const String& text);

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름을 가진 첫 번째 자식 요소를 얻는다.
		///
		/// @param	name	찾을 요소 이름.
		///
		/// @return	자식 핸들. 그런 자식이 없으면 무효한 핸들.
		XmlNode child(const String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름을 가진 첫 번째 자식 요소를 얻되, 없으면 만들어서 돌려준다.
		///
		/// @param	name	찾거나 만들 요소 이름.
		///
		/// @return	기존 자식 또는 새로 만든 자식. 이 핸들이 무효하면 무효한 핸들.
		XmlNode touch(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief	새 자식 요소를 덧붙인다.
		///
		/// @c touch() 와 달리 항상 새 요소를 만들므로 같은 이름을 가진 자식이 여럿
		/// 생길 수 있다.
		///
		/// @param	name	새 자식의 요소 이름.
		///
		/// @return	새 자식. 이 핸들이 무효하면 무효한 핸들.
		XmlNode append(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름을 가진 첫 번째 자식 요소를 지운다.
		///
		/// @param	name	지울 요소 이름.
		///
		/// @return	자식을 지웠으면 @c true.
		bool removeChild(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름을 가진 속성을 지운다.
		///
		/// @param	name	지울 속성 이름.
		///
		/// @return	속성을 지웠으면 @c true.
		bool removeAttr(const String& name);

		/// @brief	@em 요소 자식의 개수를 얻는다.
		/// @return	요소 자식의 개수. 핸들이 무효하면 @c 0.
		int numChildren() const;

		/// @brief	모든 @em 요소 자식을 문서 순서대로 얻는다.
		/// @return	요소 자식들. 핸들이 무효하면 빈 목록.
		std::vector<XmlNode> children() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	속성이 존재하는지 알려준다.
		///
		/// @param	name	속성 이름.
		///
		/// @return	이 요소에 그 속성이 있으면 @c true.
		bool hasAttr(const String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	문자열 속성을 읽는다.
		///
		/// @param	name	속성 이름.
		/// @param	def 	(선택) 속성이 없을 때 돌려줄 값.
		///
		/// @return	속성 값 또는 @p def.
		String attr(const String& name, const String& def = String()) const;

		/// @brief	문자열 리터럴을 기본값으로 써서 문자열 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값 또는 @p def.
		String attr(const String& name, const wchar_t* def) const;

		/// @brief	32비트 정수 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값. 속성이 없으면 @p def.
		///			속성이 있으나 해석할 수 없으면 @p def 가 아니라 @c 0 이 나온다.
		INT32 attr(const String& name, INT32 def) const;

		/// @brief	64비트 정수 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값. 속성이 없으면 @p def.
		///			속성이 있으나 해석할 수 없으면 @p def 가 아니라 @c 0 이 나온다.
		INT64 attr(const String& name, INT64 def) const;

		/// @brief	단정도 실수 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값. 속성이 없으면 @p def.
		///			속성이 있으나 해석할 수 없으면 @p def 가 아니라 @c 0 이 나온다.
		float attr(const String& name, float def) const;

		/// @brief	배정도 실수 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값. 속성이 없으면 @p def.
		///			속성이 있으나 해석할 수 없으면 @p def 가 아니라 @c 0 이 나온다.
		double attr(const String& name, double def) const;

		/// @brief	불리언 속성을 읽는다.
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없을 때 돌려줄 값.
		/// @return	속성 값. 속성이 없으면 @p def.
		///			속성이 있을 때는 값이 @c '1', @c 't', @c 'T', @c 'y', @c 'Y' 중
		///			하나로 시작할 때만 @c true 이고, 그 외에는 @p def 가 아니라
		///			@c false 가 나온다.
		bool attr(const String& name, bool def) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	색상 속성을 읽는다.
		///
		/// 저장 표현은 레거시 형식인 콤마 구분 @c "a, r, g, b," 문자열이다.
		///
		/// @param	name	속성 이름.
		/// @param	def 	속성이 없거나 변환할 수 없을 때 돌려줄 값.
		///
		/// @return	속성 값 또는 @p def.
		rgba attr(const String& name, rgba def) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	문자열 속성을 기록하며, 없으면 만든다.
		///
		/// @param	name 	속성 이름.
		/// @param	value	속성 값.
		///
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, const String& value);

		/// @brief	문자열 속성을 기록하며, 없으면 만든다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값. @c nullptr 은 빈 문자열로 저장된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, const wchar_t* value);

		/// @brief	32비트 정수 속성을 기록하며, 없으면 만든다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, INT32 value);

		/// @brief	64비트 정수 속성을 기록하며, 없으면 만든다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, INT64 value);

		/// @brief	단정도 실수 속성을 기록하며, 없으면 만든다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값. 기록된 문자열은 같은 값으로 정확히 복원된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, float value);

		/// @brief	배정도 실수 속성을 기록하며, 없으면 만든다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값. 기록된 문자열은 같은 값으로 정확히 복원된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, double value);

		/// @brief	불리언 속성을 @c "true" 또는 @c "false" 로 기록한다.
		/// @param	name 	속성 이름.
		/// @param	value	속성 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, bool value);

		///-------------------------------------------------------------------------------------------------
		/// @brief	색상 속성을 레거시 형식인 @c "a, r, g, b," 로 기록한다.
		///
		/// @param	name 	속성 이름.
		/// @param	value	속성 값.
		///
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool set(const String& name, rgba value);

	private:
		explicit XmlNode(pugi::xml_node_struct* node);

		friend class XmlDocument;

		pugi::xml_node_struct* m_node;	///< 소유 문서 안을 가리키는 비소유 포인터.
	};




	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	자신이 나눠준 모든 노드를 소유하는 XML 문서.
	///
	/// 문서를 복사하면 트리 전체가 깊은 복사된다. 문서에서 얻은 모든 @c XmlNode 는
	/// 그 문서의 메모리를 가리키므로, 문서를 파괴하거나 @c parse() / @c load() 를
	/// 다시 호출하면 이전에 얻은 모든 노드 핸들이 무효해진다는 점에 주의한다.
	///
	/// @code
	/// rg::XmlDocument doc(L"Rigel");
	/// doc.root().append(L"Item").set(L"Value", L"text");
	/// doc.save(L"C:\\temp\\table.xml");
	/// @endcode
	class RIGELCORE_API XmlDocument
	{
	public:
		/// @brief	루트 요소가 없는 빈 문서를 만든다.
		///
		/// 이 상태에서도 @c parse() 나 @c load() 로 내용을 채울 수 있다.
		XmlDocument();

		/// @brief	XML 선언과 빈 루트 요소를 가진 문서를 만든다.
		/// @param	rootName	루트 요소의 이름.
		explicit XmlDocument(const String& rootName);

		/// @brief	트리 전체를 깊은 복사하는 복사 생성자.
		/// @param	rhs	복사할 문서.
		XmlDocument(const XmlDocument& rhs);

		/// @brief	트리 전체를 깊은 복사하는 복사 대입 연산자.
		/// @param	rhs	복사할 문서.
		/// @return	이 문서에 대한 참조.
		XmlDocument& operator=(const XmlDocument& rhs);

		/// @brief	소멸자. 이 문서에서 얻은 모든 노드 핸들을 무효화한다.
		~XmlDocument();

		/// @brief	루트 요소를 얻는다.
		/// @return	루트 요소. 문서에 루트가 없으면 무효한 핸들.
		XmlNode root();

		///-------------------------------------------------------------------------------------------------
		/// @brief	XML 문자열을 파싱해 이 문서의 내용을 교체한다.
		///
		/// @param	xml	파싱할 XML 텍스트.
		///
		/// @return	텍스트를 성공적으로 파싱했으면 @c true.
		bool parse(const String& xml);

		/// @brief	문서 전체를 한 줄짜리 XML 문자열로 직렬화한다.
		/// @return	직렬화된 문서.
		String toString() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	파일을 파싱해 이 문서의 내용을 교체한다.
		///
		/// @param	path	읽을 파일의 경로.
		///
		/// @return	파일을 읽고 파싱하는 데 성공했으면 @c true.
		bool load(const String& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	문서를 UTF-8 인코딩 파일로, 공백 두 칸 들여쓰기로 기록한다.
		///
		/// @p path 에서 없는 디렉터리는 만들어 준다. @p path 에 디렉터리 구분자가 없으면
		/// 현재 작업 디렉터리에 파일을 만든다.
		///
		/// @param	path	기록할 파일의 경로.
		///
		/// @exception	rg::FileError	파일을 기록할 수 없을 때 발생한다.
		void save(const String& path) const;

	private:
		pugi::xml_document* m_doc;	///< 백엔드 문서에 대한 소유 포인터.
	};
}
