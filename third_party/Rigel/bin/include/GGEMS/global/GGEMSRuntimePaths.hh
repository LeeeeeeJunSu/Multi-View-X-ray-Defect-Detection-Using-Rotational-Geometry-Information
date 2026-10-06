#ifndef GUARD_GGEMS_GLOBAL_GGEMSRUNTIMEPATHS_HH
#define GUARD_GGEMS_GLOBAL_GGEMSRUNTIMEPATHS_HH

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
  \file GGEMSRuntimePaths.hh

  \brief Runtime override for the OpenCL kernel source path and the OpenCL
  include path (RigelSim integration patch). By default GGEMS bakes the
  build-machine absolute paths (OPENCL_KERNEL_PATH / GGEMS_PATH from
  GGEMSConfiguration.hh) into the binary, which breaks deployment to another
  machine unless the same directory layout is reproduced. These setters allow
  a host application to redirect both paths at runtime.

  Opt-in: when a setter is never called (or called with NULL/empty string)
  the behaviour is byte-identical to the legacy baked-path behaviour.

  CALL-ORDER CONSTRAINT: set_ggems_include_path() must be called BEFORE the
  first call to GGEMSOpenCLManager::GetInstance() (i.e. before any other
  GGEMS API touching OpenCL) because the "-I <include>" compilation option is
  frozen in the manager constructor (SetOpenCLCompilationOptions).
  set_ggems_kernel_path() must be called before the first source/solid
  Initialize() that compiles a kernel; calling both setters first thing at
  process start is the recommended pattern.

  \author RigelSim integration
  \date Tuesday July 7, 2026
*/

#include <string>

#include "GGEMS/global/GGEMSExport.hh"

/*!
  \fn std::string GGEMSGetKernelPath(void)
  \return directory containing the OpenCL kernel .cl sources
  \brief runtime kernel path if set, otherwise the baked OPENCL_KERNEL_PATH
*/
std::string GGEMSGetKernelPath(void);

/*!
  \fn std::string GGEMSGetIncludePath(void)
  \return directory passed to the OpenCL compiler as -I option
  \brief runtime include path if set, otherwise the baked GGEMS_PATH "/include"
*/
std::string GGEMSGetIncludePath(void);

/*!
  \fn void set_ggems_kernel_path(char const* path)
  \param path - directory containing the OpenCL kernel .cl sources
  \brief override the baked OPENCL_KERNEL_PATH at runtime (NULL/empty resets to baked)
*/
extern "C" GGEMS_EXPORT void set_ggems_kernel_path(char const* path);

/*!
  \fn void set_ggems_include_path(char const* path)
  \param path - directory passed to the OpenCL compiler as -I option
  \brief override the baked GGEMS_PATH "/include" at runtime (NULL/empty resets to baked).
  Must be called before the first GGEMSOpenCLManager::GetInstance().
*/
extern "C" GGEMS_EXPORT void set_ggems_include_path(char const* path);

#endif // GUARD_GGEMS_GLOBAL_GGEMSRUNTIMEPATHS_HH
