///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGradientVectorFlow.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Gradient Vector Flow (Xu & Prince 1998) — 에지맵의 gradient 를 확산시킨 외력장.
	///
	/// 에지맵 f(에지에서 큰 값)로부터 벡터장 u 를 계산한다:
	/// @code
	/// u_t = μ∇²u − |∇f|²(u − ∇f)
	/// @endcode
	/// 에지 근처에서는 u≈∇f, 균질 영역에서는 확산으로 벡터가 전파되어 Snake 의 capture range 를
	/// 넓히고 오목(concave) 영역 진입을 가능하게 한다.
	///
	/// ### 수치 스킴
	/// - 반응항은 pointwise semi-implicit: `u_new = (u + dt·(μ∇²u + b·∇f)) / (1 + dt·b)`,
	///   b=|∇f|² — 반응항은 dt 와 무관하게 무조건 안정. dt 는 확산 한계만 따른다:
	///   @c timeStep=0(자동)이면 `dt = 0.9/(2·μ·Σᵢ1/hᵢ²)`. 수동 @c timeStep>0 은 사용자가
	///   확산 안정 조건 `μ·dt·Σᵢ1/hᵢ² ≤ 1/2` 를 보장해야 한다.
	/// - ∇f 와 b 는 시작 시 1회 사전계산(반복은 읽기만), Jacobi ping-pong.
	///
	/// ### 에지맵 권장 사항
	/// **에지맵은 [0,1] 로 정규화해 넣는 것을 권장**한다. 반응-확산 평형이 b=|∇f|² 와 μ 의
	/// **비**에 의존하므로, 강도 스케일이 큰 에지맵(예: 원시 CT 의 gradient)은 μ 도 강도² 로
	/// 키워야 같은 거동이 된다(수치 자체는 semi-implicit 이라 발산하지 않음).
	///
	/// ### Snake 조합 레시피 (@see rg::SnakeActiveContour)
	/// @code
	/// auto blurred = rgImageGaussianBlur(image.get(), 1.5f);
	/// auto edge    = rgImageGradientMagnitude(blurred.get());      // 에지에서 큰 값
	/// // edge 를 [0,1] 정규화 후:
	/// rg::ImageGradientVectorFlow<2>::Param gp;                    // mu=0.2, iterations=80
	/// gp.normalize = true;                                         // Snake 외력은 단위 힘장 권장
	/// auto force = rgImageGradientVectorFlow(edge.get(), gp);      // Snake 의 forceField 로 사용
	/// @endcode
	/// @warning Snake 조합 시 @c normalize=true(단위 힘장)를 권장한다 — 미정규화 장은 에지에서
	///          먼 곳(오목 채널 내부 등)에서 크기가 감쇠해 스네이크 장력에 밀려 진입에 실패할 수
	///          있다(U자 팬텀 실측: 미정규화 14.5px 정지 vs 정규화 1.2px 도달).
	/// Snake 와 조합할 때는 픽셀 좌표 전제이므로 @c spacing=1 을 사용한다(GVF 자체는 spacing 지원).
	///
	/// @tparam	Dim	영상 차원(2 또는 3).
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGradientVectorFlow
	{
	public:
		/// @brief GVF 파라미터.
		struct Param
		{
			float mu = 0.2f;					///< 확산(평활) 가중 μ. 에지맵 [0,1] 정규화 전제의 기본값.
			uint iterations = 80;				///< 반복 수(고정 작업량). 확산 도달 거리 ∝ √(μ·dt·반복).
			float timeStep = 0.0f;				///< 시간 스텝. 0 이면 확산 안정 한계 자동.
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);	///< voxel 간격. Snake 조합 시 1 권장.
			bool normalize = false;				///< true 면 출력 벡터를 단위벡터화(방향장).
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	GVF 벡터장을 계산한다.
		/// @param 		   	edgeMap	에지맵 f(@c float, 에지에서 큰 값 — [0,1] 정규화 권장).
		/// @param [in,out]	output 	출력 벡터장(크기/메모리타입/디바이스 일치 필요).
		/// @param 		   	param  	파라미터.
		static void execute(Image<float, Dim>* edgeMap, Image<Vector<float, Dim>, Dim>* output, const Param& param = Param());
	};
}

/// @ingroup IPFunction
/// @brief GVF 벡터장을 계산해 @p output 에 기록한다. @see rg::ImageGradientVectorFlow
template <uint Dim>
void rgImageGradientVectorFlow(rg::Image<float, Dim>* edgeMap, rg::Image<rg::Vector<float, Dim>, Dim>* output,
	const typename rg::ImageGradientVectorFlow<Dim>::Param& param = typename rg::ImageGradientVectorFlow<Dim>::Param())
{
	rg::ImageGradientVectorFlow<Dim>::execute(edgeMap, output, param);
}

/// @ingroup IPFunction
/// @brief GVF 벡터장을 새로 할당해 반환한다. @see rg::ImageGradientVectorFlow
template <uint Dim>
typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer rgImageGradientVectorFlow(rg::Image<float, Dim>* edgeMap,
	const typename rg::ImageGradientVectorFlow<Dim>::Param& param = typename rg::ImageGradientVectorFlow<Dim>::Param())
{
	typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer output =
		rg::Image<rg::Vector<float, Dim>, Dim>::New(edgeMap->getMemType(), edgeMap->getSize(), edgeMap->getDeviceID());
	rg::ImageGradientVectorFlow<Dim>::execute(edgeMap, output.get(), param);
	return output;
}
