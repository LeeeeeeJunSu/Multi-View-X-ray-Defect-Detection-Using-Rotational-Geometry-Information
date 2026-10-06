#pragma once

#include <memory>
#include <string>
#include "RgBasicDefs.h"

#ifndef RIGELCORE_API
#ifdef RIGELCORE_EXPORTS
#	define RIGELCORE_API __declspec(dllexport)
#else
#	define RIGELCORE_API __declspec(dllimport)
#endif
#endif

namespace rg
{

	/**
	 * @ingroup CoreEnum
	 * @brief LogMap::get()에서 존재하지 않는 인스턴스 이름을 요청했을 때의 처리 정책입니다.
	 */
	enum LogMissingPolicy
	{
		LogCreateIfMissing,		///< 요청한 이름이 없으면 로그 인스턴스를 생성합니다.
		LogReturnNullIfMissing,	///< 요청한 이름이 없으면 null을 반환합니다.
		LogThrowIfMissing		///< 요청한 이름이 없으면 std::runtime_error를 던집니다.
	};

	/**
	 * @ingroup CoreEnum
	 * @brief LogInstance::getStatus()에서 확인할 수 있는 마지막 비치명적 실패 원인입니다.
	 */
	enum LogFailureReason
	{
		LogFailureNone,				///< 기록된 실패가 없습니다.
		LogFailureDirectoryCreate,	///< 로그 디렉터리를 생성하거나 준비하지 못했습니다.
		LogFailureFileOpen,			///< 기본 로그 파일을 열지 못했습니다.
		LogFailureFallbackOpen,		///< fallback 로그 파일을 열지 못했습니다.
		LogFailureWrite,			///< 로그 쓰기에 실패했습니다.
		LogFailureDeleteExpired		///< 만료된 로그 삭제에 실패했습니다.
	};

	/**
	 * @ingroup CoreClass
	 * @brief LogMap이 소유한 모든 LogInstance에 공통으로 적용되는 옵션입니다.
	 */
	struct LogMapOptions
	{
		std::wstring directory;						///< 이 map의 모든 인스턴스 로그 파일을 저장할 디렉터리입니다.
		std::wstring fileNamePrefix = L"";			///< 각 인스턴스 이름 앞에 붙일 선택적 파일명 접두사입니다.
		int retentionDays = 30;						///< 보관 기간입니다. 음수이면 만료 로그 삭제를 비활성화합니다.
		RgLogLevel defaultLevel = RgLogNotice;		///< map 기본 레벨을 사용하는 인스턴스의 기본 로그 레벨입니다.
		LogMissingPolicy missingPolicy = LogCreateIfMissing;	///< 존재하지 않는 이름에 대한 LogMap::get() 동작입니다.
		bool fallbackOnOpenFailure = true;			///< true이면 기본 파일을 열 수 없을 때 {name}.{date}.{pid}.log를 엽니다.
	};

	/**
	 * @ingroup CoreClass
	 * @brief LogInstance를 생성하거나 갱신할 때 사용하는 인스턴스별 옵션입니다.
	 */
	struct LogInstanceOptions
	{
		RgLogLevel level = RgLogNotice;				///< useMapDefaultLevel이 false일 때 사용할 명시적 인스턴스 레벨입니다.
		bool useMapDefaultLevel = true;				///< true이면 인스턴스가 LogMapOptions::defaultLevel을 따릅니다.
	};

	/**
	 * @ingroup CoreClass
	 * @brief LogInstance의 실행 중 상태입니다.
	 */
	struct LogStatus
	{
		bool writable = false;						///< 활성 파일이 열려 있고 마지막 쓰기 경로가 사용 가능하면 true입니다.
		LogFailureReason lastFailure = LogFailureNone;	///< 마지막 실패 원인입니다. 이후 쓰기에 성공하면 LogFailureNone으로 초기화됩니다.
		std::wstring activeFilePath;				///< 현재 사용 중인 기본 또는 fallback 파일 경로입니다.
		std::wstring lastFailureMessage;			///< 마지막 실패에 대한 사람이 읽을 수 있는 상세 메시지입니다.
	};

	/**
	 * @ingroup CoreClass
	 * @brief LogMap이 소유하는 고객사 공개용 날짜별 파일 로그 인스턴스입니다.
	 *
	 * 기본 사용 예:
	 *
	 * @code
	 * LogMap logs({ L"D:\\Logs", L"", 30, RgLogNotice });
	 * auto dicomLog = logs.get(L"Dicom");
	 * dicomLog->write(RgLogWarning, L"Study load failed: %s", studyUid.c_str());
	 * dicomLog->setLevel(RgLogVerbose);
	 * @endcode
	 *
	 * 각 인스턴스는 map 디렉터리에 {fileNamePrefix}{instanceName}.yyyyMMdd.log
	 * 형식으로 기록합니다. 각 줄 앞에는 HH:mm:ss 시간이 붙습니다.
	 * 오래된 파일은 인스턴스 생성 시점과 로그 기록 중 날짜가 바뀌는 시점에 삭제됩니다.
	 * 로그 실패는 getStatus()로 확인할 수 있으며 호출자를 종료시키지 않아야 합니다.
	 */
	class RIGELCORE_API LogInstance
	{
	public:
		/**
		 * @brief 이름을 가진 날짜별 파일 로그 인스턴스를 생성합니다.
		 * @param name 파일명에 사용되는 논리적 인스턴스 이름입니다.
		 * @param mapOptions 디렉터리, 보관 기간, 접두사, 기본 레벨 공통 옵션입니다.
		 * @param instanceOptions 초기 인스턴스별 레벨 옵션입니다.
		 */
		LogInstance(const std::wstring& name, const LogMapOptions& mapOptions, const LogInstanceOptions& instanceOptions = LogInstanceOptions());

		/**
		 * @brief 현재 파일 스트림을 닫습니다.
		 */
		~LogInstance();

		/**
		 * @brief 이 인스턴스의 공통 map 옵션을 교체하고 필요한 경우 날짜별 파일을 다시 엽니다.
		 * @param options 새 공통 옵션입니다.
		 */
		void configureMapOptions(const LogMapOptions& options);

		/**
		 * @brief 인스턴스별 레벨 옵션을 교체합니다.
		 * @param options 이 인스턴스에 적용할 새 레벨 정책입니다.
		 */
		void configureInstanceOptions(const LogInstanceOptions& options);

		/**
		 * @brief 이 인스턴스에 명시적 로그 레벨을 설정합니다.
		 * @param level 기록할 최소 레벨입니다. RgLogSilent이면 기록하지 않습니다.
		 */
		void setLevel(RgLogLevel level);

		/**
		 * @brief 이 인스턴스에 적용 중인 최소 로그 레벨을 반환합니다.
		 */
		RgLogLevel getLevel() const;

		/**
		 * @brief 이 인스턴스가 map 기본 레벨을 따르고 있으면 true를 반환합니다.
		 */
		bool usesMapDefaultLevel() const;

		/**
		 * @brief 지정한 레벨의 메시지가 기록 대상인지 확인합니다.
		 * @param level 확인할 메시지 레벨입니다.
		 */
		bool shouldLog(RgLogLevel level) const;

		/**
		 * @brief 현재 필터를 통과하면 메시지를 기록합니다.
		 * @param level 메시지 레벨입니다.
		 * @param message 메시지 본문입니다.
		 */
		void write(RgLogLevel level, const std::wstring& message);

		/**
		 * @brief 현재 필터를 통과하면 메시지를 포맷한 뒤 기록합니다.
		 * @param level 메시지 레벨입니다.
		 * @param format printf 스타일의 wide-character 포맷 문자열입니다.
		 */
		void write(RgLogLevel level, const wchar_t* format, ...);

		/**
		 * @brief 현재 쓰기 가능 상태, 활성 파일 경로, 마지막 실패 정보를 반환합니다.
		 */
		LogStatus getStatus() const;

		/**
		 * @brief 활성 파일은 유지한 채 lastFailure와 lastFailureMessage를 초기화합니다.
		 */
		void clearStatus();

		/**
		 * @brief 논리적 인스턴스 이름을 반환합니다.
		 */
		std::wstring getName() const;

		/**
		 * @brief 현재 사용 중인 기본 또는 fallback 날짜별 로그 파일 경로를 반환합니다.
		 */
		std::wstring getCurrentFilePath() const;

	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};

	/**
	 * @ingroup CoreClass
	 * @brief 공통 디렉터리, 보관 기간, 기본 레벨 정책을 가진 이름별 LogInstance를 소유합니다.
	 */
	class RIGELCORE_API LogMap
	{
	public:
		/**
		 * @brief 이름별 LogInstance를 소유하는 map을 생성합니다.
		 * @param options 이 map에서 생성되는 인스턴스에 적용할 공통 옵션입니다.
		 */
		explicit LogMap(const LogMapOptions& options = LogMapOptions());

		/**
		 * @brief 소유한 모든 인스턴스를 파괴합니다.
		 */
		~LogMap();

		/**
		 * @brief 공통 옵션을 교체하고 기존 인스턴스에 적용합니다.
		 * @param options 새 공통 옵션입니다.
		 */
		void configure(const LogMapOptions& options);

		/**
		 * @brief 현재 공통 옵션을 반환합니다.
		 */
		LogMapOptions getOptions() const;

		/**
		 * @brief LogMapOptions::missingPolicy에 따라 이름이 일치하는 인스턴스를 가져옵니다.
		 * @param name 논리적 인스턴스 이름입니다.
		 * @return 기존 또는 새로 생성된 인스턴스입니다. 정책이 LogReturnNullIfMissing이면 null일 수 있습니다.
		 * @throws std::runtime_error 정책이 LogThrowIfMissing이고 이름이 없을 때 던집니다.
		 */
		std::shared_ptr<LogInstance> get(const std::wstring& name);

		/**
		 * @brief 새로 생성하지 않고 기존 이름의 인스턴스를 찾습니다.
		 * @param name 논리적 인스턴스 이름입니다.
		 * @return 기존 인스턴스 또는 null입니다.
		 */
		std::shared_ptr<LogInstance> find(const std::wstring& name) const;

		/**
		 * @brief 새 인스턴스를 생성하거나 기존 인스턴스에 새 인스턴스별 옵션을 적용합니다.
		 * @param name 논리적 인스턴스 이름입니다.
		 * @param instanceOptions 인스턴스별 레벨 옵션입니다.
		 */
		std::shared_ptr<LogInstance> createOrUpdate(const std::wstring& name, const LogInstanceOptions& instanceOptions = LogInstanceOptions());

		/**
		 * @brief 지정한 이름의 인스턴스를 map에서 제거합니다.
		 * @param name 논리적 인스턴스 이름입니다.
		 * @return 인스턴스가 제거되었으면 true입니다.
		 */
		bool remove(const std::wstring& name);

		/**
		 * @brief 모든 인스턴스를 map에서 제거합니다.
		 */
		void clear();

		/**
		 * @brief map 기본 레벨을 변경하고 map 기본 레벨을 사용하는 인스턴스에 반영합니다.
		 * @param level 새 기본 레벨입니다.
		 */
		void setDefaultLevel(RgLogLevel level);

		/**
		 * @brief 지정한 이름의 인스턴스에 명시적 레벨을 설정합니다.
		 * @param name 논리적 인스턴스 이름입니다. missing policy가 허용하면 인스턴스를 생성합니다.
		 * @param level 새 명시적 레벨입니다.
		 */
		void setLevel(const std::wstring& name, RgLogLevel level);

	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};

	/**
	 * @ingroup CoreFunction
	 * @brief 프로세스 전역 기본 고객사 로그 map을 반환합니다.
	 */
	RIGELCORE_API LogMap& logMap();
}
