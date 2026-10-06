#pragma once
#include "RigelCore/RgMatrix.hpp"
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgSignal.hpp"





namespace rg
{
	namespace internals
	{
		enum WindowCornerConstants{TopLeft, TopRight,	BottomLeft, BottomRight };

		class RIGELVIZ_API DisplayTransform2D : public Object
		{
		public:
			using Self = DisplayTransform2D;
			rgClassNameMacro(DisplayTransform2D);

			RgFastSignal<void()> DisplayTransformUpdatedEvent;
			
		public:
			DisplayTransform2D(RgMatrix3x3f& viewTransform, RgMatrix3x3f& rootTransform, bool verticalFlip);
			DisplayTransform2D(RgMatrix3x3f& viewTransform, RgMatrix3x3f& rootTransform, WindowCornerConstants windowCorner);
			virtual ~DisplayTransform2D();
			
		public:
			void setWindowCorner(WindowCornerConstants val);
			WindowCornerConstants  getWindowCorner() const;

		public:
			
			void setWindowRect(const RgPoint2f& org, const RgSize2f& size);
			void setWindowRect(const RgBox2f& val);
			RgBox2f getWindowRect() const;
			
			void setWindowOrg(const RgPoint2f& val);
			const RgPoint2f& getWindowOrg() const;

			void setWindowSize(const RgSize2f& val);
			const RgSize2f& getWindowSize() const;

			RgPoint2f getWindowCenter() const;

			

			void setViewportRect(const RgPoint2f& org, const RgSize2f& size);
			void setViewportRect(const RgBox2f& val);
			RgBox2f getViewportRect() const;

			void setViewportAndWindowRect(const RgPoint2f& viewportOrg, const RgSize2f& viewportSize,
				const RgPoint2f& windowOrg, const RgSize2f& windowSize);

			void setViewportOrg(const RgPoint2f& val);
			const RgPoint2f& getViewportOrg() const;

			void setViewportSize(const RgSize2f& val);
			const RgSize2f& getViewportSize() const;

			RgPoint2f getViewportCenter() const;
			
		public:
			void updateTransformMatrix();
			RgPoint2f	getDevicePoint(const RgPoint2f& pt);
			RgPoint2f	getRootPoint(const RgPoint2f& pt);

		public:
			void copyOf(Self* rhs);
			bool equals(Self* rhs) const;
			void printSelf(std::wostream& os, Indent indent) const override;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const
			{
				archive(
					rgMakeNvp2("WinOrg", m_windowOrg),
					rgMakeNvp2("WinSize", m_windowSize),
					rgMakeNvp2("ViewOrg", m_viewportOrg),
					rgMakeNvp2("ViewSize", m_viewportSize),
					rgMakeNvp2("Corner", m_windowCorner));
			}

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version)
			{
				archive(
					rgMakeNvp2("WinOrg", m_windowOrg),
					rgMakeNvp2("WinSize", m_windowSize),
					rgMakeNvp2("ViewOrg", m_viewportOrg),
					rgMakeNvp2("ViewSize", m_viewportSize),
					rgMakeNvp2("Corner", m_windowCorner));
				updateTransformMatrix();
			}			

		private:
			RgMatrix3x3f& m_viewTransform;
			RgMatrix3x3f& m_rootTransform;
			RgPoint2f	m_windowOrg;
			RgSize2f	m_windowSize;
			RgPoint2f	m_viewportOrg;
			RgSize2f	m_viewportSize;
			WindowCornerConstants m_windowCorner;
		};

		class RIGELVIZ_API OpenGLDisplayTransform2D : public DisplayTransform2D
		{
		public:
			OpenGLDisplayTransform2D(RgMatrix3x3f& viewTransform, RgMatrix3x3f& rootTransform);
		};

		class RIGELVIZ_API Direct2DDisplayTransform2D : public DisplayTransform2D
		{
		public:
			Direct2DDisplayTransform2D(RgMatrix3x3f& viewTransform, RgMatrix3x3f& rootTransform);
		};
	}
}

