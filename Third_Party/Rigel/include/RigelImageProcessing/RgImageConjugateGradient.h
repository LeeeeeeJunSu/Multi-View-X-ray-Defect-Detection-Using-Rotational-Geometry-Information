///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageConjugateGradient.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	선형 시스템 A*x = b 에서 행렬 A 를 곱하는 연산자의 추상 인터페이스.
	///
	/// 켤레기울기법(Conjugate Gradient)은 A 를 직접 저장하지 않고 "A*x" 연산만 필요로 한다.
	/// 이 클래스를 상속해 execute() 에 행렬-벡터 곱을 구현한다.
	///
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	class ConjugateGradientMatrixA
	{
	public:
		using Self = ConjugateGradientMatrixA;
		using Pointer = std::shared_ptr<ConjugateGradientMatrixA>;

	public:
		using ImageType = rg::Image<T, Dim>;
		using ImagePtr = typename ImageType::Pointer;

	public:
		virtual ~ConjugateGradientMatrixA() {}

	public:
		/// @brief	output = A * X 를 계산한다.
		virtual void execute(ImagePtr X, ImagePtr output) = 0;

	protected:
		ConjugateGradientMatrixA() {}
	};




	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	대칭 양정치(SPD) 선형 시스템 A*x = b 를 켤레기울기법으로 푸는 필터.
	///
	/// A 는 ConjugateGradientMatrixA 연산자로 주입한다. 고정 반복 횟수(기본 5)로 동작하며,
	/// setTolerance() 로 상대 잔차 기준 수렴 판정을 켤 수 있다(기본 0 = off, 고정 반복).
	///
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ConjugateGradientImageFilter
	{
	public:
		using Self = ConjugateGradientImageFilter<T, Dim>;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(ConjugateGradientImageFilter);

	public:
		using ImageType = rg::Image<T, Dim>;
		using ImagePtr = typename ImageType::Pointer;
		using SystemMatrixType = ConjugateGradientMatrixA<T, Dim>;
		using SystemMatrixPtr = typename SystemMatrixType::Pointer;

	public:
		virtual ~ConjugateGradientImageFilter();

	public:
		/// @brief	행렬-벡터 곱 연산자 A 를 설정한다.
		void setA(SystemMatrixPtr val) { m_A = val; }

		/// @brief	우변 벡터 b 를 설정한다.
		void setB(ImagePtr val) { m_B = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	전처리기(preconditioner) M^-1 을 설정한다(선택).
		///
		/// 전처리기는 z = M^-1 * r 을 계산하는 연산자다(execute(r, z)). 설정하면 전처리 켤레기울기법
		/// (PCG)으로 동작한다. 설정하지 않으면(기본) z-경로를 아예 생략해 기존 CG 와
		/// 산술(연산 순서까지) 동일하게 동작한다.
		///
		/// @param	val	전처리 연산자(예: Jacobi 대각 나눗셈). nullptr 이면 전처리 없음.
		void setPreconditioner(SystemMatrixPtr val) { m_Preconditioner = val; }

		/// @brief	최대 반복 횟수를 설정한다(기본 5). 픽셀 수를 넘지 않도록 내부에서 잘린다.
		void setNumOfIterations(int val) { m_NumberOfIterations = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	수렴 판정 허용오차(상대 잔차 2-노름 기준)를 설정한다.
		///
		/// ||r_k||_2 <= tolerance * ||r_0||_2 이면 조기 종료한다.
		/// 기본값 0 은 수렴 판정을 끄고(=off) 고정 반복으로 동작해 기존 동작과 동일하다.
		///
		/// @param	val	상대 잔차 허용오차. 0 이면 수렴 판정 비활성.
		void setTolerance(double val) { m_Tolerance = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	반복별 잔차 2-노름(||r_k||_2) 기록을 반환한다.
		///
		/// execute() 시작 시 초기화되며, 반복마다 한 개씩 추가된다. 조기 종료 시 크기가 반복 횟수보다 작다.
		const std::vector<double>& getResidualCosts() { return m_ResidualCosts; }

		/// @brief	x 를 초기 추정값으로 A*x = b 를 풀어 x_out 에 해를 기록한다.
		void execute(ImagePtr x, ImagePtr x_out);

	protected:
		ConjugateGradientImageFilter();

	private:
		void executePlain(ImagePtr x_k, int numIterations);
		void executePreconditioned(ImagePtr x_k, int numIterations);

	private:
		SystemMatrixPtr m_A;
		SystemMatrixPtr m_Preconditioner;
		ImagePtr m_B;
		int m_NumberOfIterations;
		double m_Tolerance;
		std::vector<double> m_ResidualCosts;

	private:
		ImagePtr r_k;
		ImagePtr p_k;
		ImagePtr Ap_k;
		ImagePtr z_k;
	};
}
