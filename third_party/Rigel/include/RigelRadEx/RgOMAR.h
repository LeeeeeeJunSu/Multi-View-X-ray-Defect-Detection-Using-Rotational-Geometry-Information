#pragma once




namespace rg
{
	namespace rad
	{
		// O-MAR(Metal Artifact Reduction for Orthopedic Implants, Philips 2012) 의 projection 도메인 보정.
		//   out = input - M·(FP(basis) - FP(class))
		// metal trace(M) 에서 basis 재구성의 전방투영과 tissue-classified prior 전방투영의 차(오차 사이노그램)를
		// 측정 투영에서 감산한다. 두 FP 항이 같은 연산자를 통과하므로 FP 모델 오차가 상쇄되어
		// 측정치와의 스케일/절단 불일치로 인한 trace 경계 불연속이 생기지 않는다(논문 등가식, 1회 반복).
		template <typename T>
		class RIGELRADEX_API OMAR
		{
		public:
			static void execute(rg::Image<T, 2>* inputProjection, rg::Image<T, 2>* basisReprojection, rg::Image<T, 2>* priorProjection, rg::Image<T, 2>* metalTrace, rg::Image<T, 2>* outProjection, rg::Stream* s);
			static void execute(rg::Image<T, 3>* inputProjection, rg::Image<T, 3>* basisReprojection, rg::Image<T, 3>* priorProjection, rg::Image<T, 3>* metalTrace, rg::Image<T, 3>* outProjection, rg::Stream* s);
		};
	}
}

template <typename T, uint Dim>
void rgOMAR(rg::Image<T, Dim>* inputProjection, rg::Image<T, Dim>* basisReprojection, rg::Image<T, Dim>* priorProjection, rg::Image<T, Dim>* metalTrace, rg::Image<T, Dim>* outProjection, rg::Stream* s = nullptr)
{
	rg::rad::OMAR<T>::execute(inputProjection, basisReprojection, priorProjection, metalTrace, outProjection, s);
}
