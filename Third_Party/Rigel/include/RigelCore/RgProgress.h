///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgProgress.h

#pragma once
#include "RgSignal.hpp"



namespace rg
{
	using ProgressEventType = RgSignal<void(const double& progress, const String& desc)>;


	class RIGELCORE_API Progress
	{
	public:
		Progress(ProgressEventType* event, double rangeMin = 0, double rangeMax = 1);
		void operator()(const double  progress_, /*0~1*/ const String& name_ = String());

	private:
		ProgressEventType* m_event;
		double m_rangeMin, m_rangeMax;
	};
}