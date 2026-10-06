#pragma once
#include "RigelCore/RgImage.h"

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
		// MdBHC voxel/pixel 연산의 공개 진입점(GPU 커널 / host omp memtype 디스패치).
		// 채널 생성과 보정은 모두 외부에서 전달한 출력 버퍼(GPU/Host 무관)에 저장한다.
		// (EBHCVolumeTransform 와 동일 구조. 실제 커널은 implementation/MdBHC.hpp/.cu.)
		template <typename T>
			class RIGELRADEX_API MdBHCVolumeTransform
		{
		public:
			// 재구성 볼륨 src(μ) → 단일 물질 채널의 질량두께 밀도장 out. wantHigh: high(true)/base(false).
			// out 은 src 와 같은 memtype/device/size 여야 한다(채널 버퍼).
			static void buildChannel(rg::Image<T, 2>* src, bool wantHigh,
				float thrBase, float thrHigh, bool soft, float widthRatio, float baseDensity, float highDensity,
				rg::Image<T, 2>* out, rg::Stream* s = nullptr);
			static void buildChannel(rg::Image<T, 3>* src, bool wantHigh,
				float thrBase, float thrHigh, bool soft, float widthRatio, float baseDensity, float highDensity,
				rg::Image<T, 3>* out, rg::Stream* s = nullptr);

			// (R_meas, ts=baseProj, tb=highProj) → R_corr = R_meas + alpha*(R_mono - R_poly).
			// meas/tsProj/tbProj 는 같은 memtype/device. out 은 임의 memtype(다르면 내부 임시버퍼 후 복사).
			static void applyCorrection(rg::Image<T, 2>* meas, rg::Image<T, 2>* tsProj, rg::Image<T, 2>* tbProj,
				float a, float b, float c, float d, float e, float k, float baseMu, float highMu, float alpha,
				rg::Image<T, 2>* out, rg::Stream* s = nullptr);
			static void applyCorrection(rg::Image<T, 3>* meas, rg::Image<T, 3>* tsProj, rg::Image<T, 3>* tbProj,
				float a, float b, float c, float d, float e, float k, float baseMu, float highMu, float alpha,
				rg::Image<T, 3>* out, rg::Stream* s = nullptr);

			// 보정장 C = R_mono - R_poly (alpha 무관). out 은 입력과 같은 memtype/device.
			// (alpha 스윕처럼 C 를 1회 계산해 여러 번 재사용할 때.)
			static void computeCorrectionField(rg::Image<T, 2>* tsProj, rg::Image<T, 2>* tbProj,
				float a, float b, float c, float d, float e, float k, float baseMu, float highMu,
				rg::Image<T, 2>* out, rg::Stream* s = nullptr);
			static void computeCorrectionField(rg::Image<T, 3>* tsProj, rg::Image<T, 3>* tbProj,
				float a, float b, float c, float d, float e, float k, float baseMu, float highMu,
				rg::Image<T, 3>* out, rg::Stream* s = nullptr);

			// out = meas + alpha*field. out 은 입력과 같은 memtype/device.
			static void applyCorrectionField(rg::Image<T, 2>* meas, rg::Image<T, 2>* field, float alpha, rg::Image<T, 2>* out, rg::Stream* s = nullptr);
			static void applyCorrectionField(rg::Image<T, 3>* meas, rg::Image<T, 3>* field, float alpha, rg::Image<T, 3>* out, rg::Stream* s = nullptr);
		};
		}
	}
}
