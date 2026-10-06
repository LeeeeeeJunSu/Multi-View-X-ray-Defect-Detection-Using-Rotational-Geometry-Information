#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include <memory>
#include <vector>

namespace rg
{
	namespace rad
	{
		struct IsocenterGeometryEstimate;

		struct IsocenterGeometryTrajectoryFrame
		{
			uint ProjectionIndex = 0;
			bool Valid = true;
			SDUV LocalSDUV;
			SDUV WorldSDUV;
		};

		enum class IsocenterGeometryTrajectoryMode
		{
			Local,
			World,
			Both
		};

		rgPointerDeclaration(IsocenterGeometryTrajectoryView);
		class RIGELRADWIDGET_API IsocenterGeometryTrajectoryView
		{
		public:
			using Self = IsocenterGeometryTrajectoryView;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(IsocenterGeometryTrajectoryView);

		public:
			IsocenterGeometryTrajectoryView();
			virtual ~IsocenterGeometryTrajectoryView();

		public:
			void initialize(HWND display);
			bool initialized() const;
			void resize();
			void render();
			void resetCamera();

			void setFrames(const std::vector<IsocenterGeometryTrajectoryFrame>& frames);
			void setFrames(const std::vector<IsocenterGeometryEstimate>& estimates);
			const std::vector<IsocenterGeometryTrajectoryFrame>& getFrames() const;

			void setMode(IsocenterGeometryTrajectoryMode mode);
			IsocenterGeometryTrajectoryMode getMode() const;

			void setCurrentFrame(uint index);
			uint getCurrentFrame() const;
			void nextFrame();
			void previousFrame();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		rgPointerDeclaration(IsocenterGeometryTrajectoryCanvas);
		class RIGELRADWIDGET_API IsocenterGeometryTrajectoryCanvas
		{
		public:
			using Self = IsocenterGeometryTrajectoryCanvas;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(IsocenterGeometryTrajectoryCanvas);

		public:
			IsocenterGeometryTrajectoryCanvas();
			virtual ~IsocenterGeometryTrajectoryCanvas();

		public:
			void setFrames(const std::vector<IsocenterGeometryTrajectoryFrame>& frames);
			void setFrames(const std::vector<IsocenterGeometryEstimate>& estimates);
			const std::vector<IsocenterGeometryTrajectoryFrame>& getFrames() const;

			void setMode(IsocenterGeometryTrajectoryMode mode);
			IsocenterGeometryTrajectoryMode getMode() const;

			void show(int width = 1400, int height = 900, const rg::String& title = L"Isocenter Geometry Trajectory");

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
