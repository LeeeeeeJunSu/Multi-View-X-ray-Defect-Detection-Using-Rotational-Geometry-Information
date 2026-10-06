///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageHoughScratchBuffer.h
///
/// @brief	Declares the image hough scratch buffer class

#pragma once


namespace rg
{
	class RIGELIMAGEPROCESSING_API HoughScratchBuffer
	{
	public:
		using Self = HoughScratchBuffer;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		template <typename T>
		static Pointer New(rg::Image<T, 2>* input)
		{
			Pointer val = New();
			val->create(input->getMemType(), input->getSize(), input->getDeviceID());
			return val;
		}

	public:
		HoughScratchBuffer();
		~HoughScratchBuffer();

	public:
		template <typename T>
		void create(rg::Image<T, 2>* input)	{create(input->getMemType(), input->getSize(), input->getDeviceID());}
		void create(RgMemType memType, const RgSize2u& size, int devID);

		template <typename T>
		bool valid(rg::Image<T, 2>* input) const { return valid(input->getMemType(), input->getSize(), input->getDeviceID()); }
		bool valid(RgMemType memType, const RgSize2u& size, int devID) const;

	public:
		RgImage2fPtr getGradientResult() const;
		RgImage2bPtr getCannyResult() const;
		
	public:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}