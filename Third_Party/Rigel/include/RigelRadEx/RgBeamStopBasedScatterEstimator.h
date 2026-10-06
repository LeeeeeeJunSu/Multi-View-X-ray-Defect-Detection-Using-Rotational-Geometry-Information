#pragma once


namespace rg
{
	namespace rad
	{
		/// @ingroup RadEnum
		/// @brief	빔 차단 기반의 산란 맵 생성 방법
		enum BeamStopMethod {
			BSA,	/// Beam Stop Array
			BHA		/// Beam Hole Array
		};


		class RIGELRADEX_API BeamStopBasedScatterEstimatorConfig
		{
		public:
			using Self = BeamStopBasedScatterEstimatorConfig;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			Pointer copy() const;

		public:
			BeamStopMethod beamStopMethod = BeamStopMethod::BSA;
			std::vector<RgPoint2f> arrayPositionInPhysicalCoord;
			double radiusInPhysicalCoord = 0.0;
			int numOfGridX = 7;
			int numOfGridY = 7;

		public:
			rg::ImageInfo<2>::Pointer rawImageInfo;
			RgMemType memType = RgMemGpu;
			int devID = 0;
		};


		rgPointerDeclaration(BeamStopBasedScatterEstimatorResult);
		class RIGELRADEX_API BeamStopBasedScatterEstimatorResult
		{
		public:
			using Self = BeamStopBasedScatterEstimatorResult;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);

		public:
			BeamStopBasedScatterEstimatorResult();
			std::vector<RgPoint2f> getPositions() const;
			std::vector<RgPoint2f> getIndexPositions() const;

			std::vector<RgPoint2f> getSamplePosition() const;
			std::vector<RgPoint2f> getSamplePositionInPixedlCoord() const;

			std::vector<float> getSampledScatterValues() const;
			std::vector<float> getSampledRawValues() const;
			std::vector<float> getScatterFractions() const;

		public:
			~BeamStopBasedScatterEstimatorResult();
			struct impl;
			std::unique_ptr<impl> pimpl;
		};

		RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const BeamStopBasedScatterEstimatorResult& result);


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		// 빔 차단 기반의 산란 맵 생성 방법
		template <typename T>
		class RIGELRADEX_API BeamStopBasedScatterEstimator : public rg::Object
		{
		public:
			using Self = BeamStopBasedScatterEstimator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(BeamStopBasedScatterEstimator);

			using ConfigPtr = typename BeamStopBasedScatterEstimatorConfig::Pointer;

		public:
			virtual ~BeamStopBasedScatterEstimator();

		public:
			void initialize(ConfigPtr val);

			const std::vector<RgPoint2f>& getArrayPositionsInPhysicalCoord() const;

		public:
			BeamStopBasedScatterEstimatorResultPtr execute(Image<T, 2>* inputImg, Image<T, 2>* beamStoppedImg, Image<T, 2>* outputScatterField);
			BeamStopBasedScatterEstimatorResultPtr estimateRawScatterField(Image<T, 2>* inputImg, Image<T, 2>* beamStoppedImg, Image<T, 2>* outputScatterField);
			BeamStopBasedScatterEstimatorResultPtr estimateScatterFraction(Image<T, 2>* inputImg, Image<T, 2>* beamStoppedImg, Image<float, 2>* scatterFraction);

		private:
			BeamStopBasedScatterEstimator();
			BeamStopBasedScatterEstimator(const Self&) = delete;
			BeamStopBasedScatterEstimator& operator=(const Self&) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> pimpl;
		};




		/// @ingroup RadFunction
		/// @brief Air 이미지로부터 빔 스톱/홀 어레이 위치 생성
		/// @param ref_img 참조 이미지 (Air 이미지)
		/// @param threshold 임계값
		/// @param numGridX 그리드 X 개수
		/// @param numGridY 그리드 Y 개수
		/// @param method 산란 맵 생성 방법
		/// @return 빔 스톱/홀 위치의 2D 포인트 벡터
		RIGELRADEX_API std::vector<std::vector<RgPoint2f>> generateBeamStopArrayPositions(RgImage2fPtr ref_img, float threshold, int numGridX, int numGridY, BeamStopMethod method = BeamStopMethod::BSA);
	}
}