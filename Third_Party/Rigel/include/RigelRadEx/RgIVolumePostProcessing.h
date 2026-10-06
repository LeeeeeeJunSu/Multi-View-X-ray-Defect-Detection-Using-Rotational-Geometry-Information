#pragma once
#include "RgVolumeList.h"





namespace rg
{
	namespace rad
	{
		template <typename InternalType>
		class RIGELRADEX_API IVolumePostProcessing : public Object
		{
		public:
			using Self = IVolumePostProcessing<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(IVolumePostProcessing);

		protected:
			IVolumePostProcessing() {}
			virtual ~IVolumePostProcessing() {}

		public:
			virtual void execute(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams) = 0;
		};



	}
}
