///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageHoughCircle.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelCore/RgSphere.hpp"
#include "RgImageHoughScratchBuffer.h"






namespace rg
{
	/// @ingroup IPEnum
	/// @brief	Polarity of circle for the hough circle detection
	enum class Polarity { 
		DontCare,	///< Both bright and dark circle
		Dark,		///< only dark circle in light background
		Bright		///< only bright circle in dark background
	};

	class HoughScratchBuffer;

	/// @ingroup IPClass
	/// @brief	A HoughCircle api.
	/// 		Represent one circle from Hough Circle detection result
	/// 		
	/// @sa @ref HoughCircle
	class RIGELIMAGEPROCESSING_API HoughCircle
	{
	public:
		/// @brief	Default constructor
		HoughCircle();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		HoughCircle(const HoughCircle& rhs) = default;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	c	 	A RgPoint2f to process.
		/// @param	r	 	A float to process.
		/// @param	p	 	A Polarity to process.
		/// @param	score	(Optional) The score.
		/// @param	mag  	(Optional) The magnitude.

		HoughCircle(const RgPoint2f& c, float r, Polarity p, float score = 0.0f, float mag = 0.0f);


		/// @brief	Destructor
		virtual ~HoughCircle();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		HoughCircle& operator=(const HoughCircle& rhs) = default;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const HoughCircle& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const HoughCircle& rhs) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the circle
		///
		/// @return	The circle.

		inline const rg::Sphere<float, 2>& getCircle() const { return m_circle; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the center
		///
		/// @return	The center of circle.

		inline const RgPoint2f& getCenter() const	{ return m_circle.center;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the radius
		///
		/// @return	The radius of circle.

		inline float getRadius() const				{ return m_circle.radius;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the score
		///
		/// @return	The score from 0 to 1. The closer it is to 1, the closer it is to a circle.

		inline float getScore() const				{ return m_score;			}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets gradient magnitude
		///
		/// @return	It represents the intensity of the boundary of the circle detected by the algorithm.

		inline float getGradientMagnitude() const	{ return m_gradientMag;		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the polarity
		///
		/// @return	The polarity representing a light or dark circle

		inline rg::Polarity getPolarity() const		{ return m_polarity;		}

	private:
		Sphere<float, 2> m_circle;
		float m_score;
		float m_gradientMag;
		Polarity m_polarity;
	};


	RIGELIMAGEPROCESSING_API std::ostream& operator << (std::ostream& os, const HoughCircle& val);


	/// @ingroup IPClass
	/// @brief	Hough Circle Detection algorithm
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageHoughCircle
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	After performing Canny boundary detection inside, the circle is detected by targeting
		/// 		the detected boundary..
		///
		/// @param        	input					 	The input.
		/// @param 		   	minR					 	The minimum radius.
		/// @param 		   	maxR					 	The maximum radius.
		/// @param 		   	maxCircles				 	The maximum number of circles to detect.
		/// @param 		   	cannythreshold			 	The cannythreshold. Threshold value to be used in
		/// 											Canny boundary detection. Since canny is
		/// 											processed in the gradient image, the threshold of
		/// 											the gradient image is set.
		/// @param 		   	suppressionDiskPercentage	The suppression disk percentage. Avoid detecting
		/// 											other circles in the vicinity of the already
		/// 											detected circle. This value is a ratio to the
		/// 											radius of the already detected circle. If 1.0 is
		/// 											set, a circle with a lower score is not detected
		/// 											within the radius of the detected circle.
		/// @param 		   	sensitivity				 	The sensitivity. Set a value between 0 and 1. If
		/// 											you want to detect a complete circle, set a value
		/// 											close to 1, and if you want to detect even a
		/// 											partial circle, set a smaller value.
		/// @param 		   	polarity				 	(Optional) The polarity. Select Dark Circle on
		/// 											Light Background / Bright Circle on Dark
		/// 											Background.
		/// @param        	buffer					 	(Optional) The scratch buffer. If
		/// 											the scratch buffer is used, the repetitive buffer
		/// 											creation process is omitted and performance is
		/// 											improved.
		/// @param        	mask					 	(Optional) The mask. Prevent the
		/// 											circle center from coming out of the masked area.
		///
		/// @return	A std::vector&lt;HoughCircle&gt;

		static std::vector<HoughCircle> execute(Image<T, 2>* input, int minR, int maxR, int maxCircles, float cannythreshold, float suppressionDiskPercentage, float sensitivity, Polarity polarity = Polarity::DontCare, HoughScratchBuffer* buffer = nullptr, MaskImage<2>* mask = nullptr);
	};




	/// @ingroup IPClass
	/// @brief	Hough Circle Detection algorithm
	class RIGELIMAGEPROCESSING_API ImageHoughCircleBinary
	{
	public:
		static std::vector<HoughCircle> execute(HoughScratchBuffer* buffer, int minR, int maxR, int maxCircles, float suppressionDiskPercentage, float sensitivity, Polarity polarity = Polarity::DontCare, MaskImage<2>* mask = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Image hough circle
///
/// @tparam	T	Generic type parameter.
/// @param        	input					 	The input.
/// @param 		   	minR					 	The minimum radius.
/// @param 		   	maxR					 	The maximum radius.
/// @param 		   	maxCircles				 	The maximum number of circles to detect.
/// @param 		   	cannythreshold			 	The cannythreshold. Threshold value to be used in
/// 											Canny boundary detection. Since canny is
/// 											processed in the gradient image, the threshold of
/// 											the gradient image is set.
/// @param 		   	suppressionDiskPercentage	The suppression disk percentage. Avoid detecting
/// 											other circles in the vicinity of the already
/// 											detected circle. This value is a ratio to the
/// 											radius of the already detected circle. If 1.0 is
/// 											set, a circle with a lower score is not detected
/// 											within the radius of the detected circle.
/// @param 		   	sensitivity				 	The sensitivity. Set a value between 0 and 1. If
/// 											you want to detect a complete circle, set a value
/// 											close to 1, and if you want to detect even a
/// 											partial circle, set a smaller value.
/// @param 		   	polarity				 	(Optional) The polarity. Select Dark Circle on
/// 											Light Background / Bright Circle on Dark
/// 											Background.
/// @param        	buffer					 	(Optional) The scratch buffer. If
/// 											the scratch buffer is used, the repetitive buffer
/// 											creation process is omitted and performance is
/// 											improved.
/// @param        	mask					 	(Optional) The mask. Prevent the
/// 											circle center from coming out of the masked area.
///
/// @return	A std::vector&lt;rg::HoughCircle&gt;

template <typename T>
inline std::vector<rg::HoughCircle> rgImageHoughCircle(rg::Image<T, 2>* input, int minR, int maxR, int maxCircles, float cannythreshold, float suppressionDiskPercentage, float sensitivity, rg::Polarity polarity = rg::Polarity::DontCare, rg::HoughScratchBuffer* buffer = nullptr, rg::MaskImage<2>* mask = nullptr)
{
	return std::move(rg::ImageHoughCircle<T>::execute(input, minR, maxR, maxCircles, cannythreshold, suppressionDiskPercentage, sensitivity, polarity, buffer, mask));
}


RIGELIMAGEPROCESSING_API std::vector<rg::HoughCircle> rgImageHoughCircle(rg::HoughScratchBuffer* buffer, int minR, int maxR, int maxCircles, float suppressionDiskPercentage, float sensitivity, rg::Polarity polarity = rg::Polarity::DontCare, rg::MaskImage<2>* mask = nullptr);
