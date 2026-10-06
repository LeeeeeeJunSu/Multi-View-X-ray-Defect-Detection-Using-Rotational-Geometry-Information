#ifndef GUARD_GGEMS_GLOBAL_GGEMSCONFIGURATION_HH
#define GUARD_GGEMS_GLOBAL_GGEMSCONFIGURATION_HH

// ************************************************************************
// * This file is part of GGEMS.                                          *
// *                                                                      *
// * GGEMS is free software: you can redistribute it and/or modify        *
// * it under the terms of the GNU General Public License as published by *
// * the Free Software Foundation, either version 3 of the License, or    *
// * (at your option) any later version.                                  *
// *                                                                      *
// * GGEMS is distributed in the hope that it will be useful,             *
// * but WITHOUT ANY WARRANTY; without even the implied warranty of       *
// * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        *
// * GNU General Public License for more details.                         *
// *                                                                      *
// * You should have received a copy of the GNU General Public License    *
// * along with GGEMS.  If not, see <https://www.gnu.org/licenses/>.      *
// *                                                                      *
// ************************************************************************

/*!
  \file GGEMSConfiguration.hh

  \brief 배포 고정본 (RigelSim packages 동봉). 원본은 CMake 가
  cmake-config/GGEMSConfiguration.hh.in 에서 configure 시 자동 생성하지만,
  배포에는 이 파일이 반드시 포함되어야 한다 — 커널 .cl 이
  (GGEMSPrimaryParticles.hh / GGEMSRandom.hh 경유) 사용하는 MAXIMUM_PARTICLES
  상수를 담기 때문이다. 이 파일이 없으면 커널 JIT 컴파일이 실패해
  initialize_ggems 에서 예외로 죽는다(배포 회귀 원인, 2026-07-07).

  경로 3종(LOGO_PATH / OPENCL_KERNEL_PATH / GGEMS_PATH)은 빌드 PC 절대경로 대신
  무해한 상대 플레이스홀더로 sanitize 했다. RigelSim GgemsImageEngine 이 WP5
  런타임 재지정(set_ggems_kernel_path / set_ggems_include_path)으로 실제 커널/
  인클루드 경로를 덮으므로, 이 baked 값은 실사용되지 않는다.

  주의: 이 packages 트리를 소스로 CMake 재빌드하면 CONFIGURE_FILE 이 이 파일을
  빌드 PC 절대경로로 덮어써 git dirty 가 발생한다. 커밋 전
  `git checkout -- packages/ggems-1.3/include/GGEMS/global/GGEMSConfiguration.hh`
  로 이 고정본을 복원하라.

  \author Julien BERT <julien.bert@univ-brest.fr>
  \author Didier BENOIT <didier.benoit@inserm.fr>
  \author LaTIM, Brest, FRANCE
  \version 1.0
  \date Wednesday October 2, 2019
*/

// 경로 3종: 무해한 플레이스홀더(런타임 WP5 재지정으로 덮임 — 실사용 안 됨).
#define LOGO_PATH "logo"
#define OPENCL_KERNEL_PATH "kernels"
#define GGEMS_PATH "."

// 필수: 커널 .cl 이 사용하는 OpenCL 버퍼 입자 수(원본 값 유지, 변경 금지).
#define MAXIMUM_PARTICLES 1048576

#endif // GUARD_GGEMS_GLOBAL_GGEMSCONFIGURATION_HH
