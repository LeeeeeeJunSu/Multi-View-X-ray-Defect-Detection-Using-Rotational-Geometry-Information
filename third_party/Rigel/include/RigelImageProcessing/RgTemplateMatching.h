#pragma once



namespace rg
{
	template <typename T, uint Dim> class TemplateMatching;

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	The trained parameter object for TemplateMatching.
	/// 		It holds the whole image size, the template image and every pre-computed buffer
	/// 		(frequency domain template, FFT plan, normalization tables) that TemplateMatching needs.
	/// 		The template image must not be larger than the whole image in any dimension.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API TemplateMatchingParam : public Object
	{
	public:
		using Self = TemplateMatchingParam;
		using Pointer = std::shared_ptr<Self>;
		static Pointer New(const Size<uint, Dim>& wholeImageSize, Image<T, Dim>* templateImage);
		rgClassNameMacro(TemplateMatchingParam);

	public:
		~TemplateMatchingParam();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the correlation map produced by the most recent TemplateMatching execution.
		/// 		It is nullptr until the first execution.

		typename Image<float, Dim>::Pointer getResult() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the mean-subtracted, zero-padded template image used by the matching.

		typename Image<float, Dim>::Pointer getTemplateImage() const;

	private:
		TemplateMatchingParam(const Size<uint, Dim>& wholeImageSize, Image<T, Dim>* templateImage);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;

		friend class TemplateMatching<T, Dim>;
	};




	/// @ingroup IPClass
	/// @brief	The TemplateMatching api.
	/// 		Rigel Implements Fast Template Matching Algorithm.
	///
	/// 		The result is the normalized correlation coefficient (NCC) of the template and
	/// 		the image window, so every value is in the range [-1, 1] and 1 means a perfect match.
	/// 		Because the score is normalized, a high contrast structure can no longer beat the
	/// 		real match, and the score is directly comparable between images.
	///
	/// 		The result map size is (W - w + 1) in every dimension, where W is the whole image size
	/// 		and w is the template size, so the last valid search position is included.
	/// 		A result coordinate is the top-left anchor of the template, i.e. the value at (x, y)
	/// 		scores the image window [x, x + w) x [y, y + h).
	///
	/// 		Every execution returns a newly allocated buffer, so a previously returned result is
	/// 		never overwritten by a later execution.
	///
	/// 		A window without meaningful variance (a flat region) is scored 0.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API TemplateMatching
	{
	public:
		static typename rg::Image<float, Dim>::Pointer execute(Image<T, Dim>* image, TemplateMatchingParam<T, Dim>* param);
	};
}



template <typename T, uint Dim>
static typename rg::Image<float, Dim>::Pointer rgTemplateMatching(rg::Image<T, Dim>* image, rg::TemplateMatchingParam<T, Dim>* param)
{
	return rg::TemplateMatching<T, Dim>::execute(image, param);
}

