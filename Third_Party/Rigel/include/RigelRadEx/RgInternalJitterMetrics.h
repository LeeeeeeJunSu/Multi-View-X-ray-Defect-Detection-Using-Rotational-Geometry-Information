#pragma once
#include "RgAutoJitterDiagnostics.h"                    // AutoJitterDiagnostics::Stage (stageName)
#include "RigelRad/RgThreeDGeometry.h"                  // ThreeDGeometry (gantryThetaRad)
#include "RigelCore/RgSize.hpp"                         // RgSize2u (parseRawSizeSuffix)
#include <vector>
#include <string>
#include <cmath>

// =================================================================================================
// InternalJitterMetrics — per-view 궤적 비교/파생 지표용 순수 수치 헬퍼 (헤더온리, 비공개).
//
//   Jitter 진단 데이터(AutoJitterDiagnostics)의 step별 곡선을 레퍼런스 궤적과 비교할 때 쓰는
//   게이지 여집합 상관 계열이다 — 저장은 하지 않고 분석(로드) 시점에 파생한다는 규약.
//   Playground(AutoJitterCorrectionTests)의 removeGaugeLS/gaugeCorr/gantryThetaRad 지역 구현의
//   라이브러리 승격판(double). float 알고리즘 경로(InternalMayoAlign::removeDcAnd1Cycle)는
//   별도로 유지된다 — 알고리즘 경로 무변경 원칙.
//   Tier-3 덤프 raw 파일명에서 크기를 얻는 parseRawSizeSuffix 도 여기 둔다 — 진단 시각화
//   (JitterAnalysisTool 의 시퀀스 display item)가 유일한 소비처이고 수치 헬퍼와 수명이 같다.
//   InternalGpuDef.hpp 의존이 없어 RigelRadEx.Tests 컴파일 표면을 깨지 않는다
//   (RgInternalJitterGeometry.h 와 같은 관례).
// =================================================================================================

namespace rg
{
	namespace rad
	{
		/// @brief step 국면(Stage)의 짧은 표기. 진단 sink 의 step label 과 JitterAnalysisTool 의
		///        재구성 프레임 이름이 같은 표기를 써야 하므로 여기서 공유한다(사본 금지).
		///        정의되지 않은 값이면 L"unknown" 을 돌려준다 — 호출부는 이 값을 이름에서 뺀다.
		static inline const wchar_t* stageName(AutoJitterDiagnostics::Stage stage)
		{
			switch (stage)
			{
			case AutoJitterDiagnostics::Stage::Coarse:        return L"coarse";
			case AutoJitterDiagnostics::Stage::Fine:          return L"fine";
			case AutoJitterDiagnostics::Stage::Gate:          return L"gate";
			case AutoJitterDiagnostics::Stage::LowFreqRefine: return L"lfx";
			case AutoJitterDiagnostics::Stage::Smoothing:     return L"smoothing";
			case AutoJitterDiagnostics::Stage::AReconSeed:    return L"aseed";
			}
			return L"unknown";
		}

		/// @brief per-view 곡선에서 게이지 성분(DC + 각도 1-cycle: c0 + a·cosθ + b·sinθ)을
		///        최소제곱(3x3 Cramer)으로 in-place 제거한다. 우리 추정과 레퍼런스 양쪽에서 제거해야
		///        게이지 부정성(관측 불가 성분)에 무관한 비교가 된다. n<3 이면 no-op, det≈0 이면 무변경.
		static inline void removeGauge1Cycle(std::vector<double>& v, const std::vector<double>& thetaRad)
		{
			const size_t n = v.size();
			if (n < 3 || thetaRad.size() < n) return;
			std::vector<double> cs(n), sn(n);
			double s1 = 0, sc = 0, ss = 0, scc = 0, sss = 0, scs = 0, sx = 0, sxc = 0, sxs = 0;
			for (size_t i = 0; i < n; i++)
			{
				cs[i] = std::cos(thetaRad[i]); sn[i] = std::sin(thetaRad[i]);
				s1 += 1.0; sc += cs[i]; ss += sn[i];
				scc += cs[i] * cs[i]; sss += sn[i] * sn[i]; scs += cs[i] * sn[i];
				sx += v[i]; sxc += v[i] * cs[i]; sxs += v[i] * sn[i];
			}
			const double m[3][3] = { { s1, sc, ss }, { sc, scc, scs }, { ss, scs, sss } };
			const double r[3] = { sx, sxc, sxs };
			auto det3 = [](const double q[3][3]) {
				return q[0][0] * (q[1][1] * q[2][2] - q[1][2] * q[2][1])
				     - q[0][1] * (q[1][0] * q[2][2] - q[1][2] * q[2][0])
				     + q[0][2] * (q[1][0] * q[2][1] - q[1][1] * q[2][0]);
			};
			const double det = det3(m);
			if (std::fabs(det) < 1e-12) return;
			double sol[3];
			for (int col = 0; col < 3; col++)
			{
				double q[3][3];
				for (int i2 = 0; i2 < 3; i2++)
					for (int j2 = 0; j2 < 3; j2++)
						q[i2][j2] = (j2 == col) ? r[i2] : m[i2][j2];
				sol[col] = det3(q) / det;
			}
			for (size_t i = 0; i < n; i++)
				v[i] -= sol[0] + sol[1] * cs[i] + sol[2] * sn[i];
		}

		/// @brief 피어슨 상관계수(게이지 제거 없음). 크기 불일치·n<2·분산 0 이면 0 반환.
		static inline double pearsonCorr(const std::vector<double>& a, const std::vector<double>& b)
		{
			const size_t n = a.size();
			if (n < 2 || b.size() != n) return 0.0;
			double ma = 0, mb = 0;
			for (size_t i = 0; i < n; i++) { ma += a[i]; mb += b[i]; }
			ma /= (double)n; mb /= (double)n;
			double sab = 0, saa = 0, sbb = 0;
			for (size_t i = 0; i < n; i++)
			{
				const double da = a[i] - ma, db = b[i] - mb;
				sab += da * db; saa += da * da; sbb += db * db;
			}
			if (saa <= 0.0 || sbb <= 0.0) return 0.0;
			return sab / std::sqrt(saa * sbb);
		}

		/// @brief 게이지 여집합 상관 — 양쪽 곡선에서 removeGauge1Cycle 후 pearsonCorr.
		///        값 복사 인자라 호출자의 곡선은 변형되지 않는다.
		static inline double gaugeCorr(std::vector<double> a, std::vector<double> b,
		                               const std::vector<double>& thetaRad)
		{
			removeGauge1Cycle(a, thetaRad);
			removeGauge1Cycle(b, thetaRad);
			return pearsonCorr(a, b);
		}

		/// @brief Tier-3 raw 파일 이름의 마지막 토큰("..._{W}x{H}.raw")에서 영상 크기를 얻는다.
		///        저장소 규약(파일 이름 끝이 이미지 크기)의 소비처다 — 덤프 raw 는 헤더가 없어
		///        시퀀스 provider 에 크기를 직접 넘겨야 한다. 형식이 어긋나거나 0 크기면 false.
		static inline bool parseRawSizeSuffix(const rg::String& fileName, RgSize2u& size)
		{
			const std::wstring name = (LPCWSTR)fileName;
			// 확장자 제거 후 마지막 '_' 뒤가 "{W}x{H}" 여야 한다.
			const size_t dot = name.find_last_of(L'.');
			const std::wstring stem = (std::wstring::npos == dot) ? name : name.substr(0, dot);
			const size_t underscore = stem.find_last_of(L'_');
			if (std::wstring::npos == underscore)
				return false;
			const std::wstring token = stem.substr(underscore + 1);
			const size_t x = token.find(L'x');
			if (std::wstring::npos == x || 0 == x || x + 1 >= token.size())
				return false;
			// stoul 은 부호를 받아 "_64x-1" 같은 토큰을 음수 랩어라운드로 통과시킨다 —
			// 구분자 'x' 와 숫자만 허용해 미리 막는다.
			for (size_t i = 0; i < token.size(); i++)
			{
				if (L'x' == token[i])
					continue;
				if (token[i] < L'0' || token[i] > L'9')
					return false;
			}
			uint w = 0, h = 0;
			try
			{
				size_t used = 0;
				w = (uint)std::stoul(token.substr(0, x), &used);
				if (used != x) return false;
				h = (uint)std::stoul(token.substr(x + 1), &used);
				if (used != token.size() - x - 1) return false;
			}
			catch (...)
			{
				return false;
			}
			if (0 == w || 0 == h)
				return false;
			size = rgSize2u(w, h);
			return true;
		}

		/// @brief per-view GantryAngle 을 unwrap(최단경로 누적 차분)해 라디안 누적각으로 반환.
		///        n 은 사용할 뷰 수(geometry 뷰 수 이하) — removeGauge1Cycle/gaugeCorr 의 θ 입력.
		static inline std::vector<double> gantryThetaRad(const ThreeDGeometry* g, uint n)
		{
			std::vector<double> th((size_t)n);
			if (nullptr == g || 0 == n) return th;
			const uint ng = (uint)g->numOfProjections();
			double acc = (ng > 0) ? (double)g->getGeometryParameter(0).GantryAngle : 0.0;
			th[0] = acc * 3.14159265358979 / 180.0;
			for (uint i = 1; i < n && i < ng; i++)
			{
				double d = (double)g->getGeometryParameter((int)i).GantryAngle
				         - (double)g->getGeometryParameter((int)i - 1).GantryAngle;
				while (d > 180.0) d -= 360.0;
				while (d < -180.0) d += 360.0;
				acc += d;
				th[(size_t)i] = acc * 3.14159265358979 / 180.0;
			}
			return th;
		}
	}
}
