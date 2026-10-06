#pragma once
#include "RgGraphicObject.h"

namespace rg
{
	namespace viz
	{
		namespace annotation_card
		{
			struct AnnotationCardLayout
			{
				RgBox2f cardBox;
				RgBox2f titleBox;
				std::vector<RgBox2f> measurementRowBoxes;
				RgBox2f descriptionBox;

				AnnotationCardRegion regionAt(const RgPoint2f& pointInDevice) const
				{
					if (cardBox.getSize(0) <= 0.0f || cardBox.getSize(1) <= 0.0f || false == cardBox.contains(pointInDevice))
						return AnnotationCardRegion::None;
					if (titleBox.getSize(1) > 0.0f && titleBox.contains(pointInDevice))
						return AnnotationCardRegion::Title;
					for (const RgBox2f& rowBox : measurementRowBoxes)
						if (rowBox.contains(pointInDevice))
							return AnnotationCardRegion::Measurement;
					if (descriptionBox.getSize(1) > 0.0f && descriptionBox.contains(pointInDevice))
						return AnnotationCardRegion::Description;
					return AnnotationCardRegion::None;
				}
			};

			inline AnnotationCardLayout layoutAnnotationCardSections(
				const RgBox2f& cardBox,
				float contentTop,
				float titleHeight,
				const std::vector<float>& measurementRowHeights,
				float descriptionHeight,
				float sectionGap,
				float rowGap)
			{
				AnnotationCardLayout result;
				result.cardBox = cardBox;
				float y = contentTop;
				if (titleHeight > 0.0f)
				{
					result.titleBox = RgBox2f(rgPoint2f(cardBox.m_min[0], y), rgPoint2f(cardBox.m_max[0], y + titleHeight));
					y += titleHeight;
					if (false == measurementRowHeights.empty() || descriptionHeight > 0.0f) y += sectionGap;
				}
				for (float rowHeight : measurementRowHeights)
				{
					result.measurementRowBoxes.push_back(RgBox2f(rgPoint2f(cardBox.m_min[0], y), rgPoint2f(cardBox.m_max[0], y + rowHeight)));
					y += rowHeight + rowGap;
				}
				if (false == measurementRowHeights.empty())
				{
					y -= rowGap;
					if (descriptionHeight > 0.0f) y += sectionGap;
				}
				if (descriptionHeight > 0.0f)
					result.descriptionBox = RgBox2f(rgPoint2f(cardBox.m_min[0], y), rgPoint2f(cardBox.m_max[0], y + descriptionHeight));
				return result;
			}
		}
	}
}
