#pragma once


namespace rg
{
	/**
	 * @ingroup CoreClass
	 * @class EnvironmentVariable
	 * @brief Windows 환경에서 환경변수 읽기, 설정, 삭제, 존재 확인을 제공하는 유틸리티 클래스
	 *
	 * 본 클래스는 WinAPI를 사용하여 현재 프로세스의 환경 변수 블록에 접근합니다.
	 *
	 * ⚠️ 모든 동작은 "현재 프로세스와 그 자식 프로세스"에만 영향을 미치며,
	 * 시스템 전체 또는 부모 프로세스에는 영향을 주지 않습니다.
	 */
	class RIGELCORE_API EnvironmentVariable 
	{
	public:
        /**
             * @brief 환경변수의 값을 읽습니다.
             *
             * @param name 환경변수 이름 (유니코드 문자열)
             * @return 환경변수 값. 존재하지 않을 경우 빈 문자열 반환.
             *
             * @note
             * - 이 함수는 항상 최신 값을 반환하기 위해 `GetEnvironmentVariableW`를 직접 호출합니다.
             * - 환경변수가 존재하지 않을 경우 빈 문자열("")을 반환합니다.
             */
        static std::wstring get(const std::wstring& name);

        /**
         * @brief 환경변수를 설정합니다. (없으면 생성, 있으면 덮어씀)
         *
         * @param name 환경변수 이름
         * @param value 환경변수 값
         *
         * @throws std::runtime_error 설정 실패 시 예외 발생
         *
         * @note
         * - 이 설정은 현재 프로세스 및 자식 프로세스에만 영향을 줍니다.
         * - 시스템 환경 변수 또는 사용자 환경 변수(레지스트리)는 변경되지 않습니다.
         */
        static void set(const std::wstring& name, const std::wstring& value);

        /**
         * @brief 환경변수를 제거합니다 (unset).
         *
         * @param name 제거할 환경변수 이름
         *
         * @throws std::runtime_error 제거 실패 시 예외 발생
         *
         * @note
         * - 이 작업은 현재 프로세스 환경 블록에서만 환경변수를 제거합니다.
         * - 부모 셸, 다른 프로세스 또는 시스템 환경 변수에는 영향을 주지 않습니다.
         */
        static void unset(const std::wstring& name);

        /**
         * @brief 환경변수가 현재 프로세스 내에 존재하는지 확인합니다.
         *
         * @param name 환경변수 이름
         * @return true 해당 환경변수가 존재함
         * @return false 해당 환경변수가 존재하지 않음
         *
         * @note
         * - `get()`과 다르게 값은 반환하지 않고 존재 여부만 판단합니다.
         * - 정확한 존재 여부를 위해 `GetEnvironmentVariableW` 호출 후 에러 코드 확인을 수행합니다.
         */
        static bool exists(const std::wstring& name);



        /**
		 * @brief 시스템 또는 사용자 환경변수를 영구적으로 설정합니다 (레지스트리 반영).
		 *
		 * @param name 환경변수 이름
		 * @param value 환경변수 값
		 * @param forSystem true일 경우 시스템 환경변수(HKLM), false일 경우 사용자 환경변수(HKCU)
		 *
		 * @throws std::runtime_error 레지스트리 열기, 쓰기 실패 시
		 *
		 * @note
		 * - 시스템 환경변수 설정 시 관리자 권한이 필요합니다.
		 * - 변경된 값은 대부분의 앱에서 재시작 이후 인식됩니다.
		 * - `WM_SETTINGCHANGE` 메시지를 브로드캐스트하여 환경변수 변경을 알립니다.
		 */
        static void setPersistent(const std::wstring& name, const std::wstring& value, bool forSystem);


        /**
		 * @brief 시스템 또는 사용자 환경변수를 영구적으로 삭제합니다.
		 *
		 * @param name 삭제할 환경변수 이름
		 * @param forSystem true이면 시스템 변수(HKLM), false이면 사용자 변수(HKCU)
		 *
		 * @throws std::runtime_error 삭제 실패 시
		 *
		 * @note
		 * - 시스템 환경변수는 관리자 권한이 필요합니다.
		 * - 일부 프로그램은 변경을 인식하려면 재시작이 필요합니다.
		 */
        static void unsetPersistent(const std::wstring& name, bool forSystem);
	};
}