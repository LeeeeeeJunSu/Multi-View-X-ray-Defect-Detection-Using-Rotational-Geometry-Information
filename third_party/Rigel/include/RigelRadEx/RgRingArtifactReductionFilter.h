#pragma once





namespace rg
{
	namespace rad
	{
		enum class RarMethod;

		// Inplace 연산 가능
		class RIGELRADEX_API RingArtifactReductionFilter : public Object
		{
		public:
			using Self = RingArtifactReductionFilter;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(RingArtifactReductionFilter);

		public:
			const Image<ushort, 3>* getInput() const;
			void setInput(Image<ushort, 3>* transmissionImage);

			const Image<ushort, 3>* getOutput() const;
			void setOutput(Image<ushort, 3>* transmissionImage);

			float getFilterStrength() const;
			void setFilterStrength(float val);

			/// sinogram 보정 방식이다. 기본값은 MeanCurveNormalization 이다.
			RarMethod getMethod() const;
			void setMethod(RarMethod val);

			/// SortingBased 전용 행 방향 median 창 크기다. 홀수 3~63 으로 보정된다.
			uint getSortMedianWindow() const;
			void setSortMedianWindow(uint val);

			/// SortingBased 전용 결함 열 검출 SNR 임계다. 검출된 결함 열에만 보정을 적용한다.
			/// 0 이면 검출 없이 모든 열에 적용한다. 음수는 0 으로 보정된다. 기본값은 3 이다.
			float getSortDefectSnr() const;
			void setSortDefectSnr(float val);

			bool getUnresponsivePixelCorrection() const;
			void setUnresponsivePixelCorrection(bool val);

			ushort getMaximumProjectionValue() const;
			void setMaximumProjectionValue(ushort val);

			void setComputationDevices(ComputationDevicesPtr devices);
			const ComputationDevicesPtr getComputationDevices() const;

			void initialize();
			void cleanUp();
			bool initialized() const;

		public:
			void execute(Win32Event& stopEvent);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			virtual ~RingArtifactReductionFilter();

		private:
			RingArtifactReductionFilter();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
