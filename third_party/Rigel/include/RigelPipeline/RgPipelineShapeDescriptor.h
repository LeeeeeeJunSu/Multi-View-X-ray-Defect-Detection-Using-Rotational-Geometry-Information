#pragma once
#include "RigelCore/RgSize.hpp"

namespace rg
{
	/**
	 * @brief 진행률 pre-pass에서 전파되는 데이터 shape의 종류이다.
	 *
	 * 같은 z 값이라도 3D 볼륨(깊이)과 2D 시퀀스(장수)는 비용 해석이 다를 수 있으므로
	 * Kind로 구분한다. weight 기본 계산은 두 경우를 동일하게 다루지만, 알고리즘 heavy
	 * Tool은 Kind를 보고 cost factor를 다르게 적용할 수 있다.
	 */
	enum class PipelineShapeKind
	{
		Unknown, ///< shape를 추정할 수 없다.
		Image2D, ///< 단일 2D 영상. Size.z는 1이다.
		Image2DSequence, ///< 2D 영상 시퀀스. Size.z가 frame 수이다.
		Image3D ///< 3D 볼륨. Size.z가 깊이이다.
	};

	/**
	 * @brief 실제 데이터 없이 데이터 크기만 설명하는 진행률용 shape descriptor.
	 *
	 * PipelineShapeDescriptor는 진행률 weight 계산을 위해 Tool 사이를 전파되는 메타데이터이다.
	 * 실제 픽셀 데이터를 옮기지 않고 dimension만 담으며, Size는 항상 x=width, y=height,
	 * z=depth(3D) 또는 frame 수(시퀀스), 단일 2D는 z=1로 채운다. Known이 false이면 추정이
	 * 불가능하다는 정상 신호이며, 이 경우 해당 Tool과 downstream은 fallback weight를 사용한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineShapeDescriptor
	{
		PipelineShapeKind Kind = PipelineShapeKind::Unknown; ///< shape 종류.
		RgSize3u Size = RgSize3u(); ///< x=width, y=height, z=depth/frame(단일 2D는 1).
		bool Known = false; ///< Size가 유효하면 true이다.

		/**
		 * @brief 알 수 없는 shape descriptor를 생성한다.
		 */
		PipelineShapeDescriptor() = default;

		/**
		 * @brief 종류와 크기를 가진 known shape descriptor를 생성한다.
		 * @param kind shape 종류.
		 * @param size dimension. z는 depth(3D) 또는 frame 수(시퀀스), 단일 2D는 1이다.
		 */
		PipelineShapeDescriptor(PipelineShapeKind kind, const RgSize3u& size)
			: Kind(kind), Size(size), Known(true)
		{
		}

		/**
		 * @brief 512x512 2D 1장 처리 비용을 1.0으로 본 상대 처리 단위 수를 반환한다.
		 * @return w*h*z 기반 element 수. unknown이거나 0 크기이면 0이다.
		 */
		double elementCount() const
		{
			if (false == Known)
				return 0.0;

			const double w = static_cast<double>(Size[0]);
			const double h = static_cast<double>(Size[1]);
			const double d = Size[2] > 0u ? static_cast<double>(Size[2]) : 1.0;
			return w * h * d;
		}
	};

	/**
	 * @brief 진행률 weight 단위 기준. 512x512 2D 1장 단순 1-pass 처리 비용을 1.0으로 정의한다.
	 */
	constexpr double PipelineProgressReferenceElementCount = 512.0 * 512.0;
}
