#pragma once

#ifdef RIGELLEARNINGPYBINDER_EXPORTS
#define RIGELLEARNINGPYBINDER_API __declspec(dllexport)
#else
#define RIGELLEARNINGPYBINDER_API __declspec(dllimport)
#ifdef _DEBUG
#pragma comment(lib, "RigelLearningPyBinderd.lib")
#else
#pragma comment(lib, "RigelLearningPyBinder.lib")
#endif
#endif

#include "RigelCore/RigelCore.h"
#include "RigelLearningCommon/RigelLearningCommon.h"

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RgLearningPyBinderAPI.h"
#endif
