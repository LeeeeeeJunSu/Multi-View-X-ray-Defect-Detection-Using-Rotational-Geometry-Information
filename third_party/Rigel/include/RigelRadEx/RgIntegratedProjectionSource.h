#pragma once
#include "RgIProjectionSource.h"
#include "RgRadExDef.h"
#include "RigelRad/RgRingArtifactReduction.h"
#include "RigelImageProcessing/RgImageProcessingScratchBuffer.h"
#include "RigelRadEx/RgScatterCorrectionParam.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ObjectScatterCorrectionScratchBuffer);
		rgPointerDeclaration(RingArtifactReductionScratchBuffer);

		using InternalType = float;
		class RIGELRADEX_API IntegratedProjectionSource : public IProjectionSource<InternalType>
		{
		public:
			using Self = IntegratedProjectionSource;
			using Pointer = std::shared_ptr<Self>;
			using SuperClass = IProjectionSource<InternalType>;
			using PixelType = ushort;
			using ProjectionType = rg::Image<PixelType, 2>;
			using ProjectionPtr = typename ProjectionType::Pointer;
			using ProjectionStackType = rg::Image<PixelType, 3>;
			using AttenuationType = rg::Image<InternalType, 2>;
			rgNewMacro(Self);
			rgClassNameMacro(IntegratedProjectionSource);

		public:
			virtual ~IntegratedProjectionSource();

		private:
			using SuperClass::setBeamHardeningCorrectionFunction;

		public:
			void setInput(ProjectionStackType* input, float offsetVal, float airVal);
			void setInput(ProjectionStackType* input, ProjectionType* offset, ProjectionType* airraw);

			void setPhotonStarvationCorrectionParam(const rg::rad::PhotonStarvationCorrectionParam& param);
			void setScatterCorrectionParam(rg::rad::IScatterCorrectionParamPtr param);
			//void setRingArtifactReductionParam(const rg::rad::RarParameter& param);
			void setBeamHardeningCorrectionFunction(rg::rad::ProjectionLinearizationFunctionPtr func);

		public:
			void init(rg::ComputationDevicesPtr devs) override;
			void clear() override;
			bool initialized() const override;
			bool supportAsyncCopy() const override;
			rg::ImageInfo<3>::Pointer getInputInfo() const override;

		private:
			void internal_execute(int engineID, const std::vector<AttenuationType*>& projList, StreamPtr* streams) override;

			void addScatterBuffer(ProjectionPtr proj);
			void executePhotonStarvationCorrection(uint bufferIdx, ProjectionPtr input, ProjectionPtr output, rg::Stream* s = nullptr);
			void executeScatterCorrection(uint bufferIdx, ProjectionPtr input, ProjectionPtr output, rg::Stream* s = nullptr);
			void executeBeamHardeningCorrection(AttenuationType* input, AttenuationType* output, rg::Stream* s = nullptr);
			//void executeRingArtifactReduction(ProjectionStackType* input, ProjectionStackType* output, rg::Stream* s = nullptr);

		protected:
			IntegratedProjectionSource();

		protected:
			bool m_initialized = false;

			// attributes
			rg::rad::PhotonStarvationCorrectionParam m_psc_param;
			rg::rad::IScatterCorrectionParamPtr m_scatter_param;
			//rg::rad::RarParameter m_rar_param;
			rg::rad::ProjectionLinearizationFunctionPtr m_bhc_function;

			// associations
			rg::ComputationDevicesPtr m_devices;
			ProjectionStackType* m_host_projection_stack = nullptr;

			// components
			ProjectionPtr m_host_airraw = nullptr;
			ProjectionPtr m_host_offset = nullptr;
			std::vector<ProjectionPtr> m_gpu_proj_list;
			std::vector<ProjectionPtr> m_gpu_temp_list;
			std::vector<ProjectionPtr> m_gpu_airraws;
			std::vector<ProjectionPtr> m_gpu_offsets;

			std::vector<rg::ScratchBuffer<PixelType, 2>> m_psc_buffers;
			std::vector<rg::rad::ObjectScatterCorrectionScratchBufferPtr> m_obj_scatter_buffers;
			std::vector<RgImage2fPtr> m_det_scatter_kernels;
			std::vector<rg::ScratchBuffer<RgComplex, 2>> m_det_scatter_buffers;
			rg::rad::ModelBasedScatterEstimator<PixelType>::Pointer m_mb_scatter_estimator;
			rg::rad::BeamStopBasedScatterEstimator<PixelType>::Pointer m_bs_scatter_estimator;
			std::vector<ProjectionPtr> m_scatter_estimated_images;
			//rg::rad::RingArtifactReductionScratchBufferPtr m_rar_buffer;
		};
	}
}
