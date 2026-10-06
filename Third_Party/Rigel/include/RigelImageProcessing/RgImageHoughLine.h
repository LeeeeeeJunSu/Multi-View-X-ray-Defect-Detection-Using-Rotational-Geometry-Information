///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageHoughLine.h

#pragma 
#include "RgImageProcessingScratchBuffer.h"
#include "RigelCore/RgLine.hpp"
#include "RgImageHoughScratchBuffer.h"



namespace rg
{
	class HoughScratchBuffer;

	///  @ingroup IPClass
	/// @brief	A class representing a single line from the result of Hough Line detection.
	/// 		The Hough line transform returns a collection of HoughLine objects.
	/// 	
	class RIGELIMAGEPROCESSING_API HoughLine
	{
	public:
		/// @brief	Default constructor
		HoughLine();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		HoughLine(const HoughLine& rhs) = default;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param 		   	dist	   	Distance of the detected lines from the origin.
		/// @param 		   	theta	   	Angles (in radians) of the detected lines' normal vectors and X-
		/// 							axis.
		/// @param 		   	houghValues	The hough values in parameter space.
		/// @param        	line	   	(Optional) The line.

		HoughLine(float dist, float theta, uint houghValues, const Line<int,2>& line = Line<int, 2>());

		/// @brief	Destructor
		virtual ~HoughLine();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A copy of this object.
		HoughLine& operator=(const HoughLine& rhs) = default;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const HoughLine& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const HoughLine& rhs) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the distance
		///
		/// @return	The distance.

		inline float getDistance() const { return m_dist; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the angle in radian
		///
		/// @return	The angle.

		inline float getAngle() const { return m_angle; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the score
		///
		/// @return	The score.

		inline uint getScore() const { return m_score; }


		inline const Line<int, 2>& getLine() const { return m_line; }

	private:
		float m_dist;
		float m_angle;
		uint m_score;
		Line<int, 2> m_line;
	};

	RIGELIMAGEPROCESSING_API std::ostream& operator << (std::ostream& os, const HoughLine& val);




	///  @ingroup IPClass
	/// @brief	A class representing a single line segment from the result of Hough Line Segment detection.
	/// 		Unlike @ref HoughLine, the segment has actual sub-pixel end points on the detected line.
	/// 		Several segments may share the same parent line (same distance/angle/score).
	///
	class RIGELIMAGEPROCESSING_API HoughLineSegment
	{
	public:
		/// @brief	Default constructor
		HoughLineSegment();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		HoughLineSegment(const HoughLineSegment& rhs) = default;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param 		   	dist	   	Distance of the parent line from the origin.
		/// @param 		   	theta	   	Angle (in radians) of the parent line's normal vector and X-axis.
		/// @param 		   	houghValues	The hough values of the parent line in parameter space.
		/// @param 		   	segment	   	The segment with sub-pixel end points.
		/// @param 		   	length	   	The segment length in pixels.
		/// @param 		   	support	   	The number of edge points supporting the segment.

		HoughLineSegment(float dist, float theta, uint houghValues, const Line<float, 2>& segment, float length, uint support);

		/// @brief	Destructor
		virtual ~HoughLineSegment();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A copy of this object.
		HoughLineSegment& operator=(const HoughLineSegment& rhs) = default;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const HoughLineSegment& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const HoughLineSegment& rhs) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the distance of the parent line
		///
		/// @return	The distance.

		inline float getDistance() const { return m_dist; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the angle of the parent line in radian
		///
		/// @return	The angle.

		inline float getAngle() const { return m_angle; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the hough score of the parent line
		///
		/// @return	The score.

		inline uint getScore() const { return m_score; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the segment with sub-pixel end points
		///
		/// @return	The segment.

		inline const Line<float, 2>& getSegment() const { return m_segment; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the segment length in pixels
		///
		/// @return	The length.

		inline float getLength() const { return m_length; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the number of edge points supporting the segment
		///
		/// @return	The support.

		inline uint getSupport() const { return m_support; }

	private:
		float m_dist;
		float m_angle;
		uint m_score;
		Line<float, 2> m_segment;
		float m_length;
		uint m_support;
	};

	RIGELIMAGEPROCESSING_API std::ostream& operator << (std::ostream& os, const HoughLineSegment& val);




	/// @ingroup IPClass
	/// @brief	line detection algorithm through Hough transform
	///
	/// @sa @ref HoughLine
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageHoughLine
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	input			   	The input image.
		/// @param 		   	dist_res		   	Interval of rho to use for line detection. The smaller it is, the more accurate the detection is, but it takes longer.
		/// @param 		   	angle_res_in_radian	Interval of theta to use in line detection. The smaller it is, the more accurate the detection is, but it takes longer.
		/// @param 		   	num_of_lines	   	Maximum number of lines to be detected
		/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection 
		/// @param 		   	minimum_line_length	The minimum length (in pixels) of the line to be detected. This value is a suggested value, and a line substantially smaller than this value may be detected.
		/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
		/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
		///
		/// @return	A std::vector&lt;HoughLine&gt;

		static std::vector<HoughLine> execute(Image<T, 2>* input, float dist_res, float angle_res_in_radian, int num_of_lines, float canny_threshold, float minimum_line_length, int suppression_radius, HoughScratchBuffer* buffer = nullptr);
	};




	/// @ingroup IPClass
	/// @brief	line segment detection algorithm through Hough transform.
	/// 		The peaks of the standard Hough transform are post-processed : the edge points near
	/// 		each detected line are projected onto the line and split into contiguous runs, so the
	/// 		actual segments (with end points) on the line are extracted. One line may produce
	/// 		multiple segments and lines without any valid segment are dropped from the result.
	///
	/// @sa @ref HoughLineSegment
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageHoughLineSegment
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	input			   	The input image.
		/// @param 		   	dist_res		   	Interval of rho to use for line detection. The smaller it is, the more accurate the detection is, but it takes longer.
		/// @param 		   	angle_res_in_radian	Interval of theta to use in line detection. The smaller it is, the more accurate the detection is, but it takes longer.
		/// @param 		   	num_of_lines	   	Maximum number of parent lines to be detected (not the number of segments).
		/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection
		/// @param 		   	min_segment_length 	The minimum length (in pixels) of the segments to be detected. Unlike @ref ImageHoughLine, this length is guaranteed for the resulting segments.
		/// @param 		   	max_gap			   	Gaps (in pixels) between edge points on the line that are smaller than or equal to this value are connected into one segment.
		/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
		/// @param 		   	corridor		   	Maximum perpendicular distance (in pixels) between the line and an edge point belonging to the line. If 0 or less, 1.5 x dist_res is used.
		/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
		///
		/// @return	A std::vector&lt;HoughLineSegment&gt; sorted by parent line score (descending), then by segment length (descending) within the same line.

		static std::vector<HoughLineSegment> execute(Image<T, 2>* input, float dist_res, float angle_res_in_radian, int num_of_lines, float canny_threshold, float min_segment_length, float max_gap, int suppression_radius = 2, float corridor = 0.0f, HoughScratchBuffer* buffer = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	hough line detection algorithm
///
/// @param        	input			   	The input image.
/// @param 		   	dist_res		   	Interval of rho to use for line detection. The smaller it is, the more accurate the detection is, but it takes longer.
/// @param 		   	angle_res_in_radian	Interval of theta to use in line detection. The smaller it is, the more accurate the detection is, but it takes longer.
/// @param 		   	num_of_lines	   	Maximum number of lines to be detected
/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection 
/// @param 		   	minimum_line_length	The minimum length (in pixels) of the line to be detected. This value is a suggested value, and a line substantially smaller than this value may be detected.
/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
///
/// @return	A std::vector&lt;rg::HoughLine&gt;


template <typename T>
inline std::vector<rg::HoughLine> rgImageHoughLine(rg::Image<T, 2>* input, 
	float dist_res, 
	float angle_res_in_radian, 
	int num_of_lines, 
	float canny_threshold, 
	float minimum_line_length,
	int suppression_radius = 2,
	rg::HoughScratchBuffer* buffer = nullptr)
{
	return std::move(rg::ImageHoughLine<T>::execute(input, dist_res, angle_res_in_radian, num_of_lines, canny_threshold, minimum_line_length, suppression_radius, buffer));
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	hough line detection algorithm with default resolution (dist_res = 1.0 / angle_res = 1 deg )
///
/// @param        	input			   	The input image.
/// @param 		   	num_of_lines	   	Maximum number of lines to be detected
/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection 
/// @param 		   	minimum_line_length	The minimum length (in pixels) of the line to be detected. This value is a suggested value, and a line substantially smaller than this value may be detected.
/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
///
/// @return	A std::vector&lt;rg::HoughLine&gt;

template <typename T>
inline std::vector<rg::HoughLine> rgImageHoughLine(rg::Image<T, 2>* input,
	int num_of_lines,
	float canny_threshold,
	float minimum_line_length,
	int suppression_radius = 2,
	rg::HoughScratchBuffer* buffer = nullptr)
{
	return std::move(rg::ImageHoughLine<T>::execute(input, 1.0f, rg::pi / 180.0f, num_of_lines, canny_threshold, minimum_line_length, suppression_radius, buffer));
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	hough line segment detection algorithm
///
/// @param        	input			   	The input image.
/// @param 		   	dist_res		   	Interval of rho to use for line detection. The smaller it is, the more accurate the detection is, but it takes longer.
/// @param 		   	angle_res_in_radian	Interval of theta to use in line detection. The smaller it is, the more accurate the detection is, but it takes longer.
/// @param 		   	num_of_lines	   	Maximum number of parent lines to be detected (not the number of segments).
/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection
/// @param 		   	min_segment_length 	The minimum length (in pixels) of the segments to be detected. This length is guaranteed for the resulting segments.
/// @param 		   	max_gap			   	Gaps (in pixels) between edge points on the line that are smaller than or equal to this value are connected into one segment.
/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
/// @param 		   	corridor		   	Maximum perpendicular distance (in pixels) between the line and an edge point belonging to the line. If 0 or less, 1.5 x dist_res is used.
/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
///
/// @return	A std::vector&lt;rg::HoughLineSegment&gt;

template <typename T>
inline std::vector<rg::HoughLineSegment> rgImageHoughLineSegment(rg::Image<T, 2>* input,
	float dist_res,
	float angle_res_in_radian,
	int num_of_lines,
	float canny_threshold,
	float min_segment_length,
	float max_gap,
	int suppression_radius = 2,
	float corridor = 0.0f,
	rg::HoughScratchBuffer* buffer = nullptr)
{
	return std::move(rg::ImageHoughLineSegment<T>::execute(input, dist_res, angle_res_in_radian, num_of_lines, canny_threshold, min_segment_length, max_gap, suppression_radius, corridor, buffer));
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	hough line segment detection algorithm with default resolution (dist_res = 1.0 / angle_res = 1 deg )
///
/// @param        	input			   	The input image.
/// @param 		   	num_of_lines	   	Maximum number of parent lines to be detected (not the number of segments).
/// @param 		   	canny_threshold	   	High threshold of Canny boundary detection
/// @param 		   	min_segment_length 	The minimum length (in pixels) of the segments to be detected. This length is guaranteed for the resulting segments.
/// @param 		   	max_gap			   	Gaps (in pixels) between edge points on the line that are smaller than or equal to this value are connected into one segment.
/// @param 		   	suppression_radius 	It prevents other lines from being detected in the vicinity of the detected line. Larger values prevent detection of other lines in a wider radius.
/// @param 		   	corridor		   	Maximum perpendicular distance (in pixels) between the line and an edge point belonging to the line. If 0 or less, 1.5 x dist_res is used.
/// @param        	buffer			   	(Optional) This is a buffer that stores the temporary buffer used for Hough transformation. If transformation for an image of the same size is used repeatedly, the performance can be improved by creating a buffer in advance and using it repeatedly.
///
/// @return	A std::vector&lt;rg::HoughLineSegment&gt;

template <typename T>
inline std::vector<rg::HoughLineSegment> rgImageHoughLineSegment(rg::Image<T, 2>* input,
	int num_of_lines,
	float canny_threshold,
	float min_segment_length,
	float max_gap = 5.0f,
	int suppression_radius = 2,
	float corridor = 0.0f,
	rg::HoughScratchBuffer* buffer = nullptr)
{
	return std::move(rg::ImageHoughLineSegment<T>::execute(input, 1.0f, rg::pi / 180.0f, num_of_lines, canny_threshold, min_segment_length, max_gap, suppression_radius, corridor, buffer));
}
