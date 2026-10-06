#pragma once
#include "RigelCore/RgSignal.hpp"



namespace rg
{
	namespace rad
	{ 
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);


		class RIGELRADEX_API AlgebraicReconstruction
		{
		public:
			AlgebraicReconstruction();
			~AlgebraicReconstruction();

		public:
			int		getNumberOfIteration() const;
			int		setNumberOfIteration(int val);

			float	getLambda() const;
			float	setLambda(float val);

			bool	getEnforcePositivity() const;
			bool	setEnforcePositivity(bool val);

		public:
			void execute(RgImage3fPtr projection, ThreeDGeometryPtr geometry, RgImage3fPtr volume, bool incrementalRecon = false);

		public:
			RgSignal<void(float)> ProgressEvent;

		private:
			int m_numOfIteration;
			float m_lambda;
			bool m_enforcePositivity;
		};
	}
}

