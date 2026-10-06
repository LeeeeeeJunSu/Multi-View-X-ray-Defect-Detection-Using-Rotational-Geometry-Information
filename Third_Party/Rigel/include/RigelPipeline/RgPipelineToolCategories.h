#pragma once

namespace rg
{
	namespace toolcategory
	{
		static const wchar_t* const ImageProcessing2D = L"ImageProcessing2D";
		static const wchar_t* const ImageProcessing2DCorrection = L"ImageProcessing2D.Correction";
		static const wchar_t* const ImageProcessing2DDenoising = L"ImageProcessing2D.Denoising";
		static const wchar_t* const ImageProcessing2DEnhancement = L"ImageProcessing2D.Enhancement";
		static const wchar_t* const ImageProcessing2DFrequency = L"ImageProcessing2D.Frequency";
		static const wchar_t* const ImageProcessing2DGeometry = L"ImageProcessing2D.Geometry";
		static const wchar_t* const ImageProcessing3D = L"ImageProcessing3D";
		static const wchar_t* const ImageProcessing3DDenoising = L"ImageProcessing3D.Denoising";
		static const wchar_t* const ImageProcessing3DEnhancement = L"ImageProcessing3D.Enhancement";
		static const wchar_t* const ImageProcessing3DGeometry = L"ImageProcessing3D.Geometry";
		static const wchar_t* const EdgeDetection2D = L"Analysis2D.EdgeDetection";
		static const wchar_t* const EdgeDetection3D = L"Analysis3D.EdgeDetection";
		static const wchar_t* const FeatureDetection2D = L"Analysis2D.FeatureDetection";
		static const wchar_t* const FeatureDetection3D = L"Analysis3D.FeatureDetection";
		static const wchar_t* const Segmentation2D = L"Segmentation2D";
		static const wchar_t* const Segmentation3D = L"Segmentation3D";
		// 정렬(Alignment) 계열. 패턴을 전역 탐색해 포즈를 얻는 Matching 과 fixed/moving 을
		// 반복 최적화로 정밀 정합하는 Registration 을 같은 뿌리 아래 둔다.
		static const wchar_t* const Alignment2D = L"Alignment2D";
		static const wchar_t* const Alignment3D = L"Alignment3D";
		static const wchar_t* const Matching2D = L"Alignment2D.Matching";
		static const wchar_t* const Matching3D = L"Alignment3D.Matching";
		static const wchar_t* const Registration2D = L"Alignment2D.Registration";
		static const wchar_t* const Registration3D = L"Alignment3D.Registration";
		static const wchar_t* const QA = L"QA";
		static const wchar_t* const QAInternal = L"QA.Internal";
		static const wchar_t* const QA2D = QA;
		static const wchar_t* const QA2DSource = L"QA.Source";
		static const wchar_t* const QA2DSink = L"QA.Sink";
		static const wchar_t* const QA2DInternal = QAInternal;
		static const wchar_t* const QA3D = QA;
		static const wchar_t* const Analysis2D = L"Analysis2D";
		static const wchar_t* const Analysis3D = L"Analysis3D";
		static const wchar_t* const LearningInference = L"Learning.Inference";
		static const wchar_t* const LearningTraining = L"Learning.Training";
	}
}
