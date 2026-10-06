#ifndef __RIGELEX_REPLACE_METAL_PARTS_FILTER__
#define __RIGELEX_REPLACE_METAL_PARTS_FILTER__


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API MetalReplacementFilter : public Object
		{
		public:
			using Self = MetalReplacementFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MetalReplacementFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~MetalReplacementFilter();

		public:
			void setComputationDevices(ComputationDevicesPtr val);
			const ComputationDevicesPtr getComputationDevices() const;

			float getHighThreshold() const;
			void setHighThreshold(float val);

			float getLowThreshold() const;
			void setLowThreshold(float val);

			Image3DPtr getVolume() const;
			void setVolume(Image3DPtr val);

			Image3DPtr getMetalVolume() const;
			void setMetalVolume(Image3DPtr val);

		public:
			void execute(Win32Event& stopEvent);

		public:
			RgSignal<void(float)> ProgressEvent;

		protected:
			MetalReplacementFilter();
			MetalReplacementFilter(const MetalReplacementFilter& rhs) = delete;
			MetalReplacementFilter& operator=(const MetalReplacementFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

	}
}
#endif