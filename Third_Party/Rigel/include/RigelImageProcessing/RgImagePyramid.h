///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImagePyramid.h

#pragma once
#include "RigelCore/RgObjectCollection.hpp"




namespace rg
{
	template <typename T, uint Dim = 2>
	class RIGELIMAGEPROCESSING_API Pyramid : public ObjectCollection<rg::Image<T, Dim>>
	{
	public:
		using Self = Pyramid<T, Dim>;
		using Pointer = std::shared_ptr<Self>;
		using ImageType = rg::Image<T, Dim>;
		using ImagePointer = typename rg::Image<T, Dim>::Pointer;
		using SizeType = rg::Size<uint, Dim>;
		rgClassNameMacro(Pyramid);

	public:
		rgNewMacro(Self);
		static Pointer New(Image<T, Dim>* img, int numLayers);
		static Pointer New(RgMemType memType, int DevID, const SizeType& sz, int numLayers);
		static Pointer New(RgMemType memType, int DevID, const SizeType& sz, const std::vector<uint>& shrinkFactors);
		
	public:
		virtual ~Pyramid() {}

	public:
		void create(RgMemType memType, int DevID, const SizeType& sz, int numLayers);

		void create(RgMemType memType, int DevID, const SizeType& sz, const std::vector<uint>& shrinkFactors);

		void save(const rg::String& dir, const rg::String& prefix, bool saveInSameDir = false);

	protected:
		Pyramid() {}
	};



	template <typename T, uint Dim = 2>
	class RIGELIMAGEPROCESSING_API ImagePyramid
	{
	public:
		using ImageType = rg::Image<T, Dim>;
		using ImagePointer = typename rg::Image<T, Dim>::Pointer;

	public:
		static void buildGaussianPyramid(Image<T, Dim>* img, float sigma, Pyramid<T, Dim>* output);

		static void buildLaplacianPyramid(Image<T, Dim>* img, float sigma, Pyramid<T, Dim>* output, Pyramid<T, Dim>* scratch = nullptr);

		static void reconstructLaplacianPyramid(Pyramid<T, Dim>* pyramid, Image<T, Dim>* output, Pyramid<T, Dim>* scratch = nullptr);
	};
}





template <typename T, uint Dim>
typename rg::Pyramid<T, Dim>::Pointer
rgBuildGaussianPyramid(rg::Image<T, Dim>* img, float sigma, uint numLayer)
{
	auto coll = rg::Pyramid<T, Dim>::New(img->getMemType(), img->getDeviceID(), img->getSize(), numLayer);
	rg::ImagePyramid<T, Dim>::buildGaussianPyramid(img, sigma, coll.get());
	return coll;
}

template <typename T, uint Dim>
void rgBuildGaussianPyramid(rg::Image<T, Dim>* img, float sigma, rg::Pyramid<T, Dim>* pyr)
{
	rg::ImagePyramid<T, Dim>::buildGaussianPyramid(img, sigma, pyr);
}









template <typename T, uint Dim>
typename rg::Pyramid<T, Dim>::Pointer
rgBuildLaplacianPyramid(rg::Image<T, Dim>* img, float sigma, uint numLayer, rg::Pyramid<T, Dim>* scratch = nullptr)
{
	auto coll = rg::Pyramid<T, Dim>::New(img->getMemType(), img->getDeviceID(), img->getSize(), numLayer);
	rg::ImagePyramid<T, Dim>::buildLaplacianPyramid(img, sigma, coll.get(), scratch);
	return coll;
}

template <typename T, uint Dim>
void rgBuildLaplacianPyramid(rg::Image<T, Dim>* img, float sigma, rg::Pyramid<T, Dim>* pyr, rg::Pyramid<T, Dim>* scratch = nullptr)
{
	rg::ImagePyramid<T, Dim>::buildLaplacianPyramid(img, sigma, pyr, scratch);
}







template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer
rgReconstructLaplacianPyramid(rg::Pyramid<T, Dim>* pyr, rg::Pyramid<T, Dim>* scratch = nullptr)
{
	if (0 == pyr->size())
		return nullptr;

	auto output = pyr->getObject(0)->copy(RgCopyNoPixels);
	rg::ImagePyramid<T, Dim>::reconstructLaplacianPyramid(pyr, output.get(), scratch);
	return output;
}


template <typename T, uint Dim>
void rgReconstructLaplacianPyramid(rg::Pyramid<T, Dim>* pyr, rg::Image<T, Dim>* output, rg::Pyramid<T, Dim>* scratch = nullptr)
{
	rg::ImagePyramid<T, Dim>::reconstructLaplacianPyramid(pyr, output, scratch);
}
