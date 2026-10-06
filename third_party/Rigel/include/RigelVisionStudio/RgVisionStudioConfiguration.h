#pragma once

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

			template <typename Archive>
			void serialize(Archive& archive)
			{
				archive(rgMakeNvp2("promptDeployShortcutAfterExport", PromptDeployShortcutAfterExport));
			}
		};

		struct RIGELVISIONSTUDIO_API StudioConfigurationSnapshot
		{
			StudioLoggingConfiguration Logging;
			StudioDeviceConfiguration Devices;
			StudioGeneralConfiguration General;

			template <typename Archive>
			void save(Archive& archive) const
			{
				archive(
					rgMakeNvp2("logging", Logging),
					rgMakeNvp2("devices", Devices),
					rgMakeNvp2("general", General));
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
			bool AnyChanged() const { return GeneralChanged || LoggingChanged || DevicesChanged; }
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
		RIGELVISIONSTUDIO_API StudioConfigurationSnapshot NormalizeStudioConfiguration(
			const StudioConfigurationSnapshot& snapshot,
			const StudioConfigurationNormalizeOptions& options);
		RIGELVISIONSTUDIO_API StudioConfigurationChangeSet ComputeStudioConfigurationChangeSet(
			const StudioConfigurationSnapshot& before,
			const StudioConfigurationSnapshot& after);
		RIGELVISIONSTUDIO_API std::vector<StudioGpuDeviceInfo> DiscoverStudioGpuDevices();
		RIGELVISIONSTUDIO_API void ApplyStudioLoggingConfigurationToLogMap(
			const StudioLoggingConfiguration& configuration,
			LogMap& logMap);
	}
}
