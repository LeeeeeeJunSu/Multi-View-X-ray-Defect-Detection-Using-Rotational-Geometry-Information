///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgTemplateBankMatching.h

#pragma once
#include <vector>



namespace rg
{
	template <uint Dim>
	class TemplateBankMatchingT;

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	The trained parameter object for TemplateBankMatchingT.
	///
	/// 		It holds a bank of same-sized templates that share one binary mask, together with
	/// 		every pre-computed buffer (frequency domain templates and mask, FFT plan, work maps).
	///
	/// 		The mask must be a binary float image (0 = excluded, non-zero = included) with the
	/// 		same size as every template. Because all bank entries share the mask, the two
	/// 		denominator correlations are computed once per input and reused by every entry.
	///
	/// 		Every template is mean-subtracted inside the mask at construction time, so the caller
	/// 		passes raw template images.
	///
	/// 		The template image must not be larger than the whole image in any dimension.
	/// 		2D / 3D and float only. Use the TemplateBankMatchingParam (2D) and
	/// 		TemplateBankMatchingParam3 (3D) aliases.

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API TemplateBankMatchingParamT : public Object
	{
	public:
		using Self = TemplateBankMatchingParamT;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(TemplateBankMatchingParamT);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates the parameter object.
		///
		/// @param	wholeImageSize	Size of the images that will be passed to prepare().
		/// @param	templates	  	The template bank. Every entry must have the same size and the
		/// 						same memory type / device as the mask.
		/// @param	mask		  	Binary float mask shared by the whole bank.

		static Pointer New(const Size<uint, Dim>& wholeImageSize,
			const std::vector<typename Image<float, Dim>::Pointer>& templates, Image<float, Dim>* mask);

	public:
		~TemplateBankMatchingParamT() override;

		uint numTemplates() const;

		/// @brief	Size of one template (= size of the mask).
		Size<uint, Dim> getTemplateSize() const;

		/// @brief	Size of the valid result region, (W - w + 1) in every dimension.
		Size<uint, Dim> getCorrSize() const;

		/// @brief	Size of the internal FFT buffers. A result map returned by matchOne has this size.
		Size<uint, Dim> getDftSize() const;

		/// @brief	Number of mask pixels (|M|).
		double getMaskPixelCount() const;

		/// @brief	sum{ (masked, mean-subtracted template)^2 } of one bank entry.
		double getTemplateNormSq(uint index) const;

	private:
		TemplateBankMatchingParamT(const Size<uint, Dim>& wholeImageSize,
			const std::vector<typename Image<float, Dim>::Pointer>& templates, Image<float, Dim>* mask);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;

		friend class TemplateBankMatchingT<Dim>;
	};


	using TemplateBankMatchingParam = TemplateBankMatchingParamT<2>;
	using TemplateBankMatchingParam3 = TemplateBankMatchingParamT<3>;




	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Masked normalized cross correlation (NCC) against a bank of templates that share
	/// 		one mask.
	///
	/// 		The result is the masked normalized correlation coefficient of the template and the
	/// 		image window, so every value is in the range [-1, 1] and 1 means a perfect match.
	/// 		A window without meaningful variance (a flat region) is scored 0.
	///
	/// 		Execution is split in two stages so that the peak memory stays at one or two result
	/// 		maps even for a large bank:
	/// 		  prepare(input, param) : input dependent work, done once per input image.
	/// 		  matchOne(param, k)    : per entry work, done once per bank entry.
	///
	/// 		A result map has the size returned by getDftSize(), but only the top-left
	/// 		getCorrSize() region is valid. A valid coordinate is the top-left anchor of the
	/// 		template, i.e. the value at (x, y) scores the image window [x, x + w) x [y, y + h).
	///
	/// 		The parameter object owns the input dependent buffers, so a single parameter instance
	/// 		must not be used from several threads at the same time.
	///
	/// 		Use the TemplateBankMatching (2D) and TemplateBankMatching3 (3D) aliases.

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API TemplateBankMatchingT
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Performs the input dependent stage (forward transform and the two shared
		/// 		denominator correlations). Must be called before matchOne.

		static void prepare(Image<float, Dim>* input, TemplateBankMatchingParamT<Dim>* param);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Produces the masked NCC map of one bank entry.
		///
		/// @param	param   	The prepared parameter object.
		/// @param	index   	Bank entry index.
		/// @param	reuseMap	(Optional) A caller owned map to write into. It must have the size
		/// 					returned by getDftSize() and the same memory type / device as the
		/// 					input. nullptr allocates a new map.
		///
		/// @return	The result map. Only the top-left getCorrSize() region is valid.
		/// 		When reuseMap is given the returned Pointer is a non-owning alias of it: it does
		/// 		not share the reference count, so it must not be kept alive beyond reuseMap.

		static typename Image<float, Dim>::Pointer matchOne(TemplateBankMatchingParamT<Dim>* param, uint index,
			Image<float, Dim>* reuseMap = nullptr);
	};


	using TemplateBankMatching = TemplateBankMatchingT<2>;
	using TemplateBankMatching3 = TemplateBankMatchingT<3>;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Performs the input dependent stage of the template bank matching.

template <uint Dim>
inline void rgTemplateBankPrepare(rg::Image<float, Dim>* input, rg::TemplateBankMatchingParamT<Dim>* param)
{
	rg::TemplateBankMatchingT<Dim>::prepare(input, param);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Produces the masked NCC map of one template bank entry.

template <uint Dim>
inline typename rg::Image<float, Dim>::Pointer rgTemplateBankMatchOne(rg::TemplateBankMatchingParamT<Dim>* param,
	uint index, rg::Image<float, Dim>* reuseMap = nullptr)
{
	return rg::TemplateBankMatchingT<Dim>::matchOne(param, index, reuseMap);
}
