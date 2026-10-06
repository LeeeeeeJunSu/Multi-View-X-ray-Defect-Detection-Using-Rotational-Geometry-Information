#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelRadEx/RgRadExDef.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOnlineGeoCalibrationResult);
		class RIGELRADWIDGET_API StaticOnlineCalibrationParameter
		{
		public:
			StaticOnlineCalibrationParameter();
			virtual ~StaticOnlineCalibrationParameter() {}

		public:
			bool findOffsetX;
			bool findInplaneRotation;
			float offsetBegin;
			float offsetEnd;
			float inplaneBegin;
			float inplaneEnd;

			bool shortScan;
			bool localScan;
			bool offsetScan;
			bool fdkWeighting;
			float dispacedCenter;
			bool absolute;

			std::vector<RgBox3f> roiInfos;
			std::vector<RgVec3f> roiRotations;
			rg::rad::ThreeDGeometryPtr geometry;
			rg::ComputationDevicesPtr devices;
			RgImage3fPtr projections;
			RgImage3usPtr transmissions;
		};

		enum class StaticOnlineCalType
		{
			OffsetX, InplaneRotation
		};

		enum class StaticOnlineCalStage
		{
			Coarse, Medium, Fine
		};

		class RIGELRADWIDGET_API StaticOnlineCalibrator
		{
		public:
			using Self = StaticOnlineCalibrator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(StaticOnlineCalibrator);

		public:
		
		public:
			virtual~StaticOnlineCalibrator();

		public:
			void initialize(HWND display, HWND pixelmap);
			void setParameter(StaticOnlineCalibrationParameter param);

			void displayImage(int roi, StaticOnlineCalType showType, StaticOnlineCalStage stage, int idx, int sliceIdx);
			void render();

			std::vector<float> getFocuslist();
			uint numResults(StaticOnlineCalType type, StaticOnlineCalStage stage);
			float getCurrentOffset();

			bool isRunning();
			bool isPreviewRunning();

			float getOptimalOffsetX();
			float getOptimalInplane();

			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();
			rg::rad::StaticOnlineGeoCalibrationResultPtr getResult();
			void clearResults();
		public:
			void execute(Win32Event& stopHandle);

		public:
			RgSignal<void()>& finishedEvent();
			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();

		protected:
			StaticOnlineCalibrator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
