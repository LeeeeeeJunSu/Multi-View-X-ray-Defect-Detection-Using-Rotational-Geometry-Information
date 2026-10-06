///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgJson.h
///
/// @brief	Rigel 프레임워크 전반에서 사용하는 경량 JSON 문서/노드 래퍼.
///
/// 이 래퍼는 내부에서 사용하는 JSON 백엔드를 완전히 숨긴다. 이 파일을 사용하는 쪽은
/// 백엔드 헤더를 포함할 필요가 없다. 메모리를 소유하는 것은 @c rg::JsonDocument 뿐이며,
/// 모든 @c rg::JsonNode 는 자신이 나온 문서 안의 경로에 묶인 비소유 핸들이다.

#pragma once
#include "RgString.h"
#include "RgRGB.hpp"
#include <string>
#include <vector>


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	@c rg::JsonDocument 안의 값 하나를 가리키는 핸들.
	///
	/// @c JsonNode 는 아무것도 소유하지 않는다. @c rg::XmlNode 와 달리 대상 값을 가리키는
	/// 포인터조차 들고 있지 않다. 대신 문서 루트에서 그 값까지 이르는 @em 경로 (객체 키와
	/// 배열 인덱스의 나열)를 들고 있다가 접근할 때마다 경로를 다시 해석한다. 백엔드가 객체
	/// 멤버와 배열 원소를 연속된 저장소에 두기 때문에 형제를 삽입하면 기존 원소의 주소가
	/// 바뀔 수 있어, 이렇게 해야만 한다.
	///
	/// 경로 바인딩에서 비롯되는 규약은 다음과 같다.
	/// - @c valid() 는 호출한 @em 그 시점에 경로를 해석한 결과다. 아직 존재하지 않는 경로를
	///   가리키는 핸들은 무효하지만, 무언가가 그 경로를 만들어 내면(예: @c touch())
	///   그 즉시 유효해진다. 이 @em 부활 은 무효해진 핸들이 영원히 무효한 @c rg::XmlNode 와
	///   의도적으로 다르게 정한 규약이다.
	/// - @c JsonDocument::parse() 나 @c JsonDocument::load() 이후에도 이전에 얻은 핸들은
	///   무효한 주소를 가리키지 않고 새 내용을 기준으로 다시 해석된다.
	/// - 다만 소유 문서가 파괴된 뒤에는 핸들을 사용해서는 안 된다.
	///
	/// 기본 생성한 핸들은 @em 무효 하며 어떤 문서에도 묶여 있지 않다. 무효한 핸들은 절대
	/// 크래시를 일으키지 않는다. 읽기 접근자는 넘겨받은 기본값을 그대로 돌려주고 변경 함수는
	/// @c false (또는 또 다른 무효한 핸들)를 돌려주므로, 아래처럼 중간 검사 없이 이어 쓰는
	/// null 전파 체인을 안전하게 작성할 수 있다.
	/// @code
	/// rg::String v = doc.root().child(L"A").child(L"B").value(L"key", L"default");
	/// @endcode
	/// 읽기 접근자는 결코 무언가를 새로 만들지 않는다.
	///
	/// @par 타입 규칙
	/// 모든 읽기는 요청한 멤버가 없을 때는 물론이고, 저장된 값을 요청한 타입으로 표현할 수
	/// 없을 때도 @p def 를 돌려준다.
	/// - 정수와 실수는 서로 읽을 수 있지만, 문자열과 숫자는 절대 서로 변환하지 않는다.
	/// - 불리언은 @c bool 오버로드로만 읽을 수 있다.
	/// - @c INT32 로 표현할 수 없는 값(또는 @c INT64 최댓값을 넘는 부호 없는 값처럼
	///   @c INT64 로 표현할 수 없는 값)은 타입 불일치로 취급해 @p def 를 돌려준다.
	/// - @c double 을 @c float 오버로드로 읽는 것은 허용하며, 이때 정밀도 손실이 있을 수 있다.
	/// - 객체와 배열 노드는 모든 @c as() 오버로드에서 @p def 를 돌려준다.
	///
	/// @note	숫자와 불리언은 텍스트가 아니라 JSON 네이티브 값으로 저장하므로 정확히
	///			왕복한다. @c NaN 과 무한대는 예외다. JSON 이 이들을 표현할 수 없으므로
	///			@c null 로 저장되며, 이후 모든 읽기는 넘겨받은 기본값을 돌려준다.
	/// @note	색상은 기존 XML 기반 설정 파일과의 호환을 위해 레거시 형식인 콤마 구분
	///			@c "a, r, g, b," 문자열 형태를 유지한다.
	class RIGELCORE_API JsonNode
	{
	public:
		/// @brief	어떤 문서에도 묶이지 않은 무효한 노드 핸들을 만든다.
		JsonNode();

		/// @brief	경로를 해석해 실제로 존재하는 값을 가리키는지 알려준다.
		/// @return	지금 이 시점에 사용할 수 있는 핸들이면 @c true.
		bool valid() const;

		/// @brief	@c valid() 와 같으며, 불리언 문맥에서 쓸 수 있다.
		explicit operator bool() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	이 핸들이 거쳐 온 객체 키를 얻는다.
		///
		/// @return	경로의 마지막 키. 배열 원소, 문서 루트, 무효한 핸들은 빈 문자열.
		String name() const;

		/// @brief	이 핸들이 JSON 객체를 가리키는지 알려준다.
		/// @return	값이 존재하고 객체이면 @c true.
		bool isObject() const;

		/// @brief	이 핸들이 JSON 배열을 가리키는지 알려준다.
		/// @return	값이 존재하고 배열이면 @c true.
		bool isArray() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름의 멤버를 얻는다.
		///
		/// 순수한 읽기이므로 아무것도 만들지 않는다. 반환된 핸들은 그 멤버 경로에 묶이므로,
		/// 나중에 그 멤버가 생기면 그때 유효해진다.
		///
		/// @param	name	찾을 멤버 이름.
		///
		/// @return	멤버 핸들. 이 핸들이 어떤 문서에도 묶여 있지 않으면 무효한 핸들.
		JsonNode child(const String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름의 멤버를 얻되, 없으면 만들어서 돌려준다.
		///
		/// 없던 멤버는 중립 상태인 @c null 로 만들어진다. 그 멤버에 다시 @c touch() 나
		/// @c set() 을 호출하면 객체로 승격되고, @c append() 를 호출하면 배열로 승격된다.
		///
		/// @param	name	찾거나 만들 멤버 이름.
		///
		/// @return	기존 멤버 또는 새로 만든 멤버. 이 핸들이 객체나 @c null 값을 가리키지
		///			않으면 무효한 핸들.
		JsonNode touch(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief	멤버가 존재하는지 알려준다.
		///
		/// @param	name	멤버 이름.
		///
		/// @return	이 핸들이 그 멤버를 가진 객체를 가리키면 @c true.
		bool has(const String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 이름의 멤버를 지운다.
		///
		/// @param	name	지울 멤버 이름.
		///
		/// @return	멤버를 지웠으면 @c true.
		bool removeChild(const String& name);

		/// @brief	멤버 또는 원소의 개수를 얻는다.
		/// @return	객체이면 멤버 개수, 배열이면 원소 개수, 그 밖의 값이면 @c 0.
		int numChildren() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	모든 멤버 또는 원소를 얻는다.
		///
		/// @return	객체이면 삽입 순서대로의 멤버 핸들, 배열이면 인덱스 순서대로의 원소 핸들.
		///			그 밖의 값이면 빈 목록.
		std::vector<JsonNode> children() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	주어진 인덱스의 배열 원소를 얻는다.
		///
		/// @param	index	0부터 시작하는 원소 인덱스.
		///
		/// @return	원소 핸들. 인덱스가 음수이거나 이 핸들이 어떤 문서에도 묶여 있지 않으면
		///			무효한 핸들.
		JsonNode at(int index) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	배열에 새 @c null 원소를 덧붙인다.
		///
		/// @c null 값은 먼저 배열로 승격되므로
		/// @code
		/// doc.root().touch(L"Recent").append().assign(L"a.raw");
		/// @endcode
		/// 처럼 아무것도 없는 상태에서 배열을 만들어 나갈 수 있다.
		///
		/// @return	새 원소. 이 핸들이 객체(빈 객체 포함)나 스칼라 값을 가리키면 무효한 핸들.
		JsonNode append();

		///-------------------------------------------------------------------------------------------------
		/// @brief	문자열 멤버를 읽는다.
		///
		/// @param	name	멤버 이름.
		/// @param	def 	(선택) 멤버가 없거나 문자열이 아닐 때 돌려줄 값.
		///
		/// @return	멤버 값 또는 @p def.
		String value(const String& name, const String& def = String()) const;

		/// @brief	문자열 리터럴을 기본값으로 써서 문자열 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나 문자열이 아닐 때 돌려줄 값.
		/// @return	멤버 값 또는 @p def.
		String value(const String& name, const wchar_t* def) const;

		/// @brief	32비트 정수 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나, 숫자가 아니거나, @c INT32 로 표현할 수 없을 때
		///					돌려줄 값.
		/// @return	멤버 값 또는 @p def.
		INT32 value(const String& name, INT32 def) const;

		/// @brief	64비트 정수 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나, 숫자가 아니거나, @c INT64 로 표현할 수 없을 때
		///					돌려줄 값.
		/// @return	멤버 값 또는 @p def.
		INT64 value(const String& name, INT64 def) const;

		/// @brief	단정도 실수 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나 숫자가 아닐 때 돌려줄 값.
		/// @return	멤버 값 또는 @p def. 저장된 @c double 은 좁혀지므로 정밀도가 손실될 수 있다.
		float value(const String& name, float def) const;

		/// @brief	배정도 실수 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나 숫자가 아닐 때 돌려줄 값.
		/// @return	멤버 값 또는 @p def.
		double value(const String& name, double def) const;

		/// @brief	불리언 멤버를 읽는다.
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나 불리언이 아닐 때 돌려줄 값.
		/// @return	멤버 값 또는 @p def. 숫자와 문자열은 결코 불리언으로 취급하지 않는다.
		bool value(const String& name, bool def) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	색상 멤버를 읽는다.
		///
		/// 저장 표현은 레거시 형식인 콤마 구분 @c "a, r, g, b," 문자열이다.
		///
		/// @param	name	멤버 이름.
		/// @param	def 	멤버가 없거나 변환할 수 없을 때 돌려줄 값.
		///
		/// @return	멤버 값 또는 @p def.
		rgba value(const String& name, rgba def) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	문자열 멤버를 기록하며, 없으면 만든다.
		///
		/// @c null 값은 먼저 객체로 승격된다.
		///
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값.
		///
		/// @return	성공하면 @c true. 이 핸들이 객체나 @c null 값을 가리키지 않으면 @c false.
		bool set(const String& name, const String& value);

		/// @brief	문자열 멤버를 기록하며, 없으면 만든다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값. @c nullptr 은 빈 문자열로 저장된다.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, const wchar_t* value);

		/// @brief	32비트 정수 멤버를 JSON 네이티브 숫자로 기록한다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, INT32 value);

		/// @brief	64비트 정수 멤버를 JSON 네이티브 숫자로 기록한다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, INT64 value);

		/// @brief	단정도 실수 멤버를 JSON 네이티브 숫자로 기록한다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값. 같은 @c float 으로 정확히 왕복한다. 단 @c NaN 과
		///					무한대는 @c null 로 저장된다.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, float value);

		/// @brief	배정도 실수 멤버를 JSON 네이티브 숫자로 기록한다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값. 같은 @c double 로 정확히 왕복한다. 단 @c NaN 과
		///					무한대는 JSON 이 표현할 수 없어 @c null 로 저장된다.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, double value);

		/// @brief	불리언 멤버를 JSON 네이티브 불리언으로 기록한다.
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값.
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, bool value);

		///-------------------------------------------------------------------------------------------------
		/// @brief	색상 멤버를 레거시 형식인 @c "a, r, g, b," 로 기록한다.
		///
		/// @param	name 	멤버 이름.
		/// @param	value	멤버 값.
		///
		/// @return	성공하면 @c true, 아니면 @c false.
		bool set(const String& name, rgba value);

		/// @brief	이 핸들 자신이 가리키는 값을 읽는다.
		/// @param	def	(선택) 노드가 없거나 문자열이 아닐 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		String as(const String& def = String()) const;

		/// @brief	문자열 리터럴을 기본값으로 써서 이 핸들 자신이 가리키는 값을 읽는다.
		/// @param	def	노드가 없거나 문자열이 아닐 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		String as(const wchar_t* def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 32비트 정수로 읽는다.
		/// @param	def	노드가 없거나, 타입이 맞지 않거나, 표현 범위를 벗어날 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		INT32 as(INT32 def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 64비트 정수로 읽는다.
		/// @param	def	노드가 없거나, 타입이 맞지 않거나, 표현 범위를 벗어날 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		INT64 as(INT64 def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 단정도 실수로 읽는다.
		/// @param	def	노드가 없거나 타입이 맞지 않을 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		float as(float def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 배정도 실수로 읽는다.
		/// @param	def	노드가 없거나 타입이 맞지 않을 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		double as(double def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 불리언으로 읽는다.
		/// @param	def	노드가 없거나 타입이 맞지 않을 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		bool as(bool def) const;

		/// @brief	이 핸들 자신이 가리키는 값을 색상으로 읽는다.
		/// @param	def	노드가 없거나 타입이 맞지 않을 때 돌려줄 값.
		/// @return	노드 값 또는 @p def.
		rgba as(rgba def) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	이 핸들이 가리키는 값을 문자열로 교체한다.
		///
		/// @c set() 과 달리 명시적인 교체다. 객체든 배열이든 문서 루트든 기존 값이 있으면
		/// 그대로 덮어쓴다.
		///
		/// @param	value	새 값.
		///
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(const String& value);

		/// @brief	이 핸들이 가리키는 값을 문자열로 교체한다.
		/// @param	value	새 값. @c nullptr 은 빈 문자열로 저장된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(const wchar_t* value);

		/// @brief	이 핸들이 가리키는 값을 32비트 정수로 교체한다.
		/// @param	value	새 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(INT32 value);

		/// @brief	이 핸들이 가리키는 값을 64비트 정수로 교체한다.
		/// @param	value	새 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(INT64 value);

		/// @brief	이 핸들이 가리키는 값을 단정도 실수로 교체한다.
		/// @param	value	새 값. @c NaN 과 무한대는 @c null 로 저장된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(float value);

		/// @brief	이 핸들이 가리키는 값을 배정도 실수로 교체한다.
		/// @param	value	새 값. @c NaN 과 무한대는 @c null 로 저장된다.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(double value);

		/// @brief	이 핸들이 가리키는 값을 불리언으로 교체한다.
		/// @param	value	새 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(bool value);

		/// @brief	이 핸들이 가리키는 값을 레거시 형식의 색상 문자열로 교체한다.
		/// @param	value	새 값.
		/// @return	성공하면 @c true, 핸들이 무효하면 @c false.
		bool assign(rgba value);

	private:
		/// @brief	문서 루트에서 이 노드까지 이르는 경로의 한 단계.
		struct Segment
		{
			std::string key;	///< UTF-8 멤버 이름. @c index 가 음수일 때 사용한다.
			int index;			///< 배열 원소 인덱스. 멤버를 가리킬 때는 음수.
		};

		JsonNode(void* root, std::vector<Segment> path);

		friend class JsonDocument;

		void* m_root;					///< 백엔드 루트 값에 대한 비소유 포인터.
		std::vector<Segment> m_path;	///< 루트에서 이 노드까지의 경로.
	};




	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	자신이 나눠준 모든 노드를 소유하는 JSON 문서.
	///
	/// 갓 생성한 문서는 빈 객체를 가지고 있으므로 @c root() 를 바로 사용할 수 있다.
	/// 문서를 복사하면 트리 전체가 깊은 복사된다.
	///
	/// 멤버 순서는 보존된다. @c children() 에서도, 직렬화 결과에서도 멤버는 만들어지거나
	/// 파싱된 순서대로 나타난다.
	///
	/// @c parse(), @c load(), 대입 연산자는 문서를 옮기지 않고 @em 내용 만 교체하므로,
	/// 앞서 얻어 둔 핸들은 계속 사용할 수 있으며 새 내용을 기준으로 다시 해석된다.
	/// 다만 문서를 파괴하면 모든 핸들이 무효해진다.
	///
	/// @code
	/// rg::JsonDocument doc;
	/// doc.root().touch(L"Item").set(L"Value", L"text");
	/// doc.save(L"C:\\temp\\table.json");
	/// @endcode
	class RIGELCORE_API JsonDocument
	{
	public:
		/// @brief	루트가 빈 객체인 문서를 만든다.
		JsonDocument();

		/// @brief	트리 전체를 깊은 복사하는 복사 생성자.
		/// @param	rhs	복사할 문서.
		JsonDocument(const JsonDocument& rhs);

		/// @brief	트리 전체를 깊은 복사하는 복사 대입 연산자.
		/// @param	rhs	복사할 문서.
		/// @return	이 문서에 대한 참조.
		JsonDocument& operator=(const JsonDocument& rhs);

		/// @brief	소멸자. 이 문서에서 얻은 모든 노드 핸들을 무효화한다.
		~JsonDocument();

		/// @brief	루트 값을 얻는다.
		/// @return	루트에 대한 핸들.
		JsonNode root();

		///-------------------------------------------------------------------------------------------------
		/// @brief	JSON 문자열을 파싱해 이 문서의 내용을 교체한다.
		///
		/// 텍스트를 파싱할 수 없으면 기존 내용을 그대로 유지한다. 이 호출에서 예외가
		/// 밖으로 새어 나가지 않는다.
		///
		/// @param	json	파싱할 JSON 텍스트.
		///
		/// @return	텍스트를 성공적으로 파싱했으면 @c true.
		bool parse(const String& json);

		/// @brief	문서 전체를 한 줄짜리 JSON 문자열로 직렬화한다.
		/// @return	직렬화된 문서.
		String toString() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	UTF-8 인코딩 파일을 파싱해 이 문서의 내용을 교체한다.
		///
		/// 선두의 바이트 순서 표식(BOM)은 허용한다. 파일을 읽거나 파싱할 수 없으면 기존
		/// 내용을 그대로 유지한다.
		///
		/// @param	path	읽을 파일의 경로.
		///
		/// @return	파일을 읽고 파싱하는 데 성공했으면 @c true.
		bool load(const String& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	문서를 UTF-8 인코딩 파일로, 공백 두 칸 들여쓰기로 기록한다.
		///
		/// 바이트 순서 표식(BOM)은 기록하지 않는다. @p path 에서 없는 디렉터리는 만들어
		/// 준다. @p path 에 디렉터리 구분자가 없으면 현재 작업 디렉터리에 파일을 만든다.
		///
		/// @param	path	기록할 파일의 경로.
		///
		/// @exception	rg::FileError	파일을 기록할 수 없을 때 발생한다.
		void save(const String& path) const;

	private:
		void* m_doc;	///< 백엔드 문서에 대한 소유 포인터. 인스턴스당 한 번만 만든다.
	};
}
