#pragma once



namespace rg
{
	template <typename T>
	class RIGELRAD_API SourceFluctuationCorrection
	{
	public:
		// Sinogram
		static void execute(rg::Image<T, 2>* src, std::vector<float>& weightTable, T maxVal, rg::Image<T, 2>* output);

		// Projection Stack
		static void execute(rg::Image<T, 3>* src, std::vector<float>& weightTable, T maxVal, rg::Image<T, 3>* output);
	};
}




template <typename T, uint Dim>
void rgSourceFluctuationCorrection(rg::Image<T, Dim>* src, const std::vector<float>& weightTable, T saturation, rg::Image<T, Dim>* output)
{
	rg::SourceFluctuationCorrection<T>::execute(src, weightTable, saturation, output);
}


