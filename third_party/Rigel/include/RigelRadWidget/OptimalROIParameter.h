#pragma once
#include "RgRadWidgetDef.h"


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OptimalROIParameter);

		class RIGELRADWIDGET_API OptimalROIParameter
		{
		public:
			using Self = OptimalROIParameter;
			using Pointer = std::shared_ptr<Self>;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object.
			rgNewMacro(Self);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Class name macro
			rgClassNameMacro(OptimalROIParameter);

		public:
			virtual ~OptimalROIParameter();

		public:
			rg::rad::ThreeDGeometryPtr getGeometry() const;
			void setGeometry(rg::rad::ThreeDGeometryPtr v);

			bool getLocalScan() const;
			void setLocalScan(bool v);

			bool getShortScan() const;
			void setShortScan(bool v);

			bool getOffsetScan() const;
			void setOffsetScan(bool v);

			float getTruncationCorrectionFactor() const;
			void setTruncationCorrectionFactor(float v);

			uint getMaxProjSize() const;
			void setMaxProjSize(uint v);

			uint getMaxNumProj() const;
			void setMaxNumProj(uint v);

			float getScanAngle() const;
			void setScanAngle(float v);

			ROIProjectionSplitOption getSplitOption() const;
			void setSplitOption(ROIProjectionSplitOption v);

			float getSplitRatio() const;
			void setSplitRatio(float v);

			bool getFovClipping() const;
			void setFovClipping(bool v);

			RgVec3f getExpansionScale() const;
			void setExpansionScale(RgVec3f v);

			bool getCancelVerticalDirection() const;
			void setCancelVerticalDirection(bool v);

			bool getShowExtraFOV() const;
			void setShowExtraFOV(bool v);

		protected: 
			OptimalROIParameter();

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
