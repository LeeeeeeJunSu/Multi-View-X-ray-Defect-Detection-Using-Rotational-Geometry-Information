#pragma once

#include "RigelCore/RigelCore.h"

#include <cereal/types/vector.hpp>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioDeviceMemoryType
		{
			SinglePrecision,
			HalfPrecision
		};

		struct RIGELVISIONSTUDIO_API StudioLoggingConfiguration
		{
			RgLogLevel LogLevel = RgLogNotice;
			String LogDirectory;
			int RetentionDays = 30;

			template <typename Archive>
			void serialize(Archive& archive)
			{
				int logLevel = static_cast<int>(LogLevel);
				archive(
					rgMakeNvp2("logLevel", logLevel),
					rgMakeNvp2("logDirectory", LogDirectory),
					rgMakeNvp2("retentionDays", RetentionDays));
				LogLevel = static_cast<RgLogLevel>(logLevel);
			}
		};

		struct RIGELVISIONSTUDIO_API StudioGpuDeviceInfo
		{
			int DeviceId = -1;
			String GraphicCardName;
			double DeviceMemoryMB = 0.0;

			template <typename Archive>
			void serialize(Archive& archive)
			{
				archive(
					rgMakeNvp2("deviceId", DeviceId),
					rgMakeNvp2("graphicCardName", GraphicCardName),
					rgMakeNvp2("deviceMemoryMB", DeviceMemoryMB));
			}
		};

		struct RIGELVISIONSTUDIO_API StudioDeviceConfiguration
		{
			std::vector<int> EnabledGpuDeviceIds;
			int MemoryPercentage = 80;
			StudioDeviceMemoryType MemoryType = StudioDeviceMemoryType::SinglePrecision;
			std::vector<StudioGpuDeviceInfo> AvailableGpus;
			double TotalMemoryMB = 0.0;

			template <typename Archive>
			void save(Archive& archive) const
			{
				int memoryType = static_cast<int>(MemoryType);
				archive(
					rgMakeNvp2("enabledGpuDeviceIds", EnabledGpuDeviceIds),
					rgMakeNvp2("memoryPercentage", MemoryPercentage),
					rgMakeNvp2("memoryType", memoryType));
			}

			template <typename Archive>
			void load(Archive& archive)
			{
				int memoryType = static_cast<int>(StudioDeviceMemoryType::SinglePrecision);
				archive(
					rgMakeNvp2("enabledGpuDeviceIds", EnabledGpuDeviceIds),
					rgMakeNvp2("memoryPercentage", MemoryPercentage));
				try
				{
					archive(rgMakeNvp2("memoryType", memoryType));
				}
				catch (...)
				{
					memoryType = static_cast<int>(StudioDeviceMemoryType::SinglePrecision);
				}
				MemoryType = static_cast<StudioDeviceMemoryType>(memoryType);
			}
		};

		struct RIGELVISIONSTUDIO_API StudioGeneralConfiguration
		{
			bool PromptDeployShortcutAfterExport = true;
			String LocaleId = L"en-US";

			template <typename Archive>
			void save(Archive& archive) const
			{
				archive(
					rgMakeNvp2("promptDeployShortcutAfterExport", PromptDeployShortcutAfterExport),
					rgMakeNvp2("localeId", LocaleId));
			}

			template <typename Archive>
			void load(Archive& archive)
			{
				archive(rgMakeNvp2("promptDeployShortcutAfterExport", PromptDeployShortcutAfterExport));
				try
				{
					archive(rgMakeNvp2("localeId", LocaleId));
				}
				catch (...)
				{
					LocaleId = L"en-US";
				}
			}
		};

		/**
		 * @brief Studio 화면 표시 설정을 저장한다.
		 *
		 * @details UI 배율과 테마는 실행 중 적용할 수 있으며, 글꼴은 다음 실행부터 적용한다.
		 */
		struct RIGELVISIONSTUDIO_API StudioAppearanceConfiguration
		{
			/// 사용자 UI 배율이다.
			float UiScale = 1.0f;
			/// Studio 테마 식별자이다.
			String ThemePreset = L"ModeDefault";
			/// 프로세스 기본 글꼴 이름이다. 빈 값은 Segoe UI를 의미한다.
			String FontFamily;

			/** @brief 화면 표시 설정을 archive에 직렬화한다. @param archive 읽기 또는 쓰기 archive. */
			template <typename Archive>
			void serialize(Archive& archive)
			{
				archive(
					rgMakeNvp2("uiScale", UiScale),
					rgMakeNvp2("themePreset", ThemePreset),
					rgMakeNvp2("fontFamily", FontFamily));
			}
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationSnapshot
		{
			StudioLoggingConfiguration Logging;
			StudioDeviceConfiguration Devices;
			StudioGeneralConfiguration General;
			/// Studio 화면 표시 설정이다.
			StudioAppearanceConfiguration Appearance;

			template <typename Archive>
			void save(Archive& archive) const
			{
				archive(
					rgMakeNvp2("logging", Logging),
					rgMakeNvp2("devices", Devices),
					rgMakeNvp2("general", General),
					rgMakeNvp2("appearance", Appearance));
			}

			template <typename Archive>
			void load(Archive& archive)
			{
				archive(
					rgMakeNvp2("logging", Logging),
					rgMakeNvp2("devices", Devices));
				try
				{
					archive(rgMakeNvp2("general", General));
				}
				catch (...)
				{
					General = StudioGeneralConfiguration();
				}
				try
				{
					archive(rgMakeNvp2("appearance", Appearance));
				}
				catch (...)
				{
					Appearance = StudioAppearanceConfiguration();
				}
			}
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationNormalizeOptions
		{
			std::vector<StudioGpuDeviceInfo> AvailableGpus;
			bool HasSavedDeviceSection = false;
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationChangeSet
		{
			bool GeneralChanged = false;
			bool LoggingChanged = false;
			bool DevicesChanged = false;
			/// 화면 표시 설정이 변경되었는지 여부이다.
			bool AppearanceChanged = false;
			bool AnyChanged() const { return GeneralChanged || LoggingChanged || DevicesChanged || AppearanceChanged; }
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationSaveResult
		{
			bool Succeeded = false;
			String Diagnostic;
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationLoadResult
		{
			bool Succeeded = false;
			bool FileExists = false;
			bool HasSavedDeviceSection = false;
			StudioConfigurationSnapshot Snapshot;
			String Diagnostic;
		};

		struct RIGELVISIONSTUDIO_API StudioLocaleBootstrapResult
		{
			String ConfiguredLocaleId = L"en-US";
			String ActiveLocaleId = L"en-US";
			Language CoreLanguage = Language::English;
			String Diagnostic;
		};

		rgPointerDeclaration(StudioConfigurationRepository);

		class RIGELVISIONSTUDIO_API StudioConfigurationRepository : public Object
		{
		public:
			using Self = StudioConfigurationRepository;
			using Pointer = StudioConfigurationRepositoryPtr;

			rgClassNameMacro(StudioConfigurationRepository);

			static StudioConfigurationRepositoryPtr New();
			static StudioConfigurationRepositoryPtr New(const String& filePath);

			static String defaultConfigurationFilePath();

			const String& getFilePath() const;
			StudioConfigurationLoadResult load() const;
			StudioConfigurationSaveResult save(const StudioConfigurationSnapshot& snapshot) const;

		protected:
			explicit StudioConfigurationRepository(const String& filePath);

		private:
			String m_filePath;
		};

		RIGELVISIONSTUDIO_API StudioConfigurationSnapshot CreateDefaultStudioConfigurationSnapshot();
		RIGELVISIONSTUDIO_API StudioLocaleBootstrapResult LoadStudioLocaleBootstrap();
		RIGELVISIONSTUDIO_API StudioLocaleBootstrapResult LoadStudioLocaleBootstrap(const String& filePath);
		RIGELVISIONSTUDIO_API StudioConfigurationSnapshot NormalizeStudioConfiguration(
			const StudioConfigurationSnapshot& snapshot,
			const StudioConfigurationNormalizeOptions& options);
		RIGELVISIONSTUDIO_API StudioConfigurationChangeSet ComputeStudioConfigurationChangeSet(
			const StudioConfigurationSnapshot& before,
			const StudioConfigurationSnapshot& after);
		RIGELVISIONSTUDIO_API std::vector<StudioGpuDeviceInfo> DiscoverStudioGpuDevices();
		/**
		 * @brief 설정의 활성 GPU 목록을 계산 디바이스 집합으로 만든다.
		 * @details 전부 비활성으로 시작해 EnabledGpuDeviceIds 에 있는 device ID 만 켠다.
		 * device ID 는 index 가 아니므로 선형 탐색으로 index 를 찾는다. ComputationDevices::enable()
		 * 은 범위 밖 index 를 조용히 무시하기 때문에, ID 를 index 자리에 바로 넣으면 잘못된 선택이
		 * 실패하지 않고 그냥 사라진다. 목록에 없는(제거되었거나 오래된) ID 는 무시한다.
		 *
		 * 이 함수는 치유하지 않는다 — 목록이 비면 활성 0개 집합을 그대로 돌려준다. 실행 경로로
		 * 배달할 때는 MakeComputationDevicesForDelivery() 를 쓴다(활성 0개를 nullptr 로 낮춘다).
		 * 가드를 이쪽으로 옮기지 말 것. 변환기가 정직해야 정규화·배달 두 층을 따로 검증할 수 있다.
		 * @param configuration 활성 GPU 목록을 담은 디바이스 설정.
		 * @return 활성 상태가 설정과 일치하는 디바이스 집합.
		 */
		RIGELVISIONSTUDIO_API ComputationDevicesPtr MakeComputationDevices(
			const StudioDeviceConfiguration& configuration);
		/**
		 * @brief 설정의 활성 GPU 목록을 실행 경로로 배달할 계산 디바이스로 만든다.
		 * @details MakeComputationDevices 와 같되, 활성 디바이스가 하나도 없으면 그 집합을
		 * 배달하지 않고 nullptr 을 돌려준다. 활성 0개 집합은 "아무 지시 없음"이 아니라 "쓸 수 있는
		 * 디바이스가 없음"이라는 지시이고, 그대로 Job 에 실리면 그 Job 의 CT Tool 이 실행 즉시
		 * 전부 실패한다. nullptr 은 이 경로가 이미 정의한 "지정 없음"이라 Tool 이 자체 폴백을 탄다.
		 * 정규화(NormalizeStudioConfiguration)가 활성 0개를 전체로 치유하지만, 가용 GPU 목록 자체가
		 * 비어 있으면 되돌릴 대상이 없다 — 장치 열거가 실패했거나 GPU 가 실제로 없는 경우다.
		 * GPU 0개는 지원 구성이 아니므로 그 상태를 지시로 굳히지 않는다.
		 *
		 * nullptr 이 폴백으로 되돌리는 것은 **아직 주입받지 않은 Job** 뿐이다. 이미 값을 받은 Job 은
		 * StudioRecipeDocument::applyComputationDevices() 가 nullptr 에 no-op 이라 직전 집합을
		 * 유지한다(세션 도중 장치 열거가 실패한 경우). 그쪽이 더 안전한 동작이라 그대로 둔다.
		 * @param configuration 활성 GPU 목록을 담은 디바이스 설정.
		 * @return 활성 디바이스가 있으면 그 집합, 하나도 없으면 nullptr.
		 */
		RIGELVISIONSTUDIO_API ComputationDevicesPtr MakeComputationDevicesForDelivery(
			const StudioDeviceConfiguration& configuration);
		RIGELVISIONSTUDIO_API void ApplyStudioLoggingConfigurationToLogMap(
			const StudioLoggingConfiguration& configuration,
			LogMap& logMap);
	}
}
