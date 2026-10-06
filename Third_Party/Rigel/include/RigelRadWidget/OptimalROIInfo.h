#pragma once

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OptimalROIInfo);

		class RIGELRADWIDGET_API OptimalROIInfo : public Object
		{
		public:
			using Self = OptimalROIInfo;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(OptimalROIInfo);

		public:
			virtual ~OptimalROIInfo();
			OptimalROIInfoPtr copy();

			RgBox3f getFOV() const;
			void setFOV(RgBox3f v);

			double getAngle(int i)const;

			RgVec3f getAngle()const;
			void setAngle(RgVec3f v);

			float getSpacing() const;
			void setSpacing(float v);

			rg::String getGroupName()const;
			void setGroupName(rg::String v);

			rg::String getName()const;
			void setName(rg::String v);

			void updateNotify();

			void setColor(rg::rgba clr);
			rg::rgba getColor() const;
			RgSignal<void(OptimalROIInfo*)> infoUpdatedEvent;

			bool isVisible()const;
			void visible(bool visible);
		protected:
			OptimalROIInfo* get();
			OptimalROIInfo();
			RgBox3f fov;
			float spacing;
			RgVec3f angle;
			rg::String name;
			rg::rgba m_color;
			bool m_visible;
			rg::String group_name;
		};
	}
}