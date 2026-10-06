#ifndef __RIGEL_RAD_EX_DEF_
#define __RIGEL_RAD_EX_DEF_

namespace rg
{
	namespace rad
	{

		/// @ingroup RadEnum
		/// @brief	A RegularizationType for statistical iterative reconstruction.
		enum class RegularizationType
		{
			NoRegularization,	///< No regularization
			Quadratic,			///< Quadratic regularization
			Huber,				///< Quadratic regularization
			TotalVariation		///< Total Variation regularization
		};

		enum class GeoCalFactor
		{
			SOD,
			SDD,
			ProjOffsetX,
			ProjOffsetY,
			SrcOffsetX,
			SrcOffsetY,
			InplaneRotation,
			OutOfPlaneRotation,
			StartAngle,
			ObjectTrajectoryInplaneRotation,
			GantryTrajectoryInplaneRotation,
		};


		enum class BackprojectionMethodType {
			Backprojection,
			FdkBackprojection,
			NonlinearBackprojection,
			NlbpReferenceMin,
			NlbpReferenceMean,
		};


		/**
		*  @ingroup RadEnum
		 * @brief Post-processing algorithms for iterative reconstruction results.
		 *
		 * This enumeration defines the types of post-processing algorithms that can be applied
		 * to the output of an iterative reconstruction method such as SIR (Statistical Iterative Reconstruction).
		 */
		enum class IterativeReconPostProcessingAlgorithm
		{
			/**
			 * @brief Mixing with FDK reconstruction.
			 *
			 * The final image is obtained by linearly blending the iterative reconstruction result
			 * with the FDK (Filtered Backprojection) reconstruction result.
			 */
			FDKMixing,

			/**
			 * @brief High-frequency fusion with FDK reconstruction.
			 *
			 * Only the high-frequency components extracted from the FDK result are combined
			 * with the iterative reconstruction result to enhance fine structures.
			 */
			FDKHighFreqFusion,

			/**
			 * @brief Detail enhancement using only the iterative reconstruction result.
			 *
			 * Post-processing such as sharpening or local contrast enhancement is applied
			 * directly to the iterative reconstruction output to improve detail visibility.
			 */
			DetailEnhancement,
		};



		enum class ScatterCorrectionMethod 
		{
			None,
			UniformScatterCorrection,
			ObjectScatterCorrection,
			DetectorScatterCorrection,
			AnalyticScatterCorrection,
			ModelBasedScatterCorrection,
			StopperBasedScatterCorrection,
		};

		struct PhotonStarvationCorrectionParam
		{
			float AirLevel = 65535.0f;
			float FilterIntensity = 0.0f;
		};

		rgPointerDeclaration(ArtifactReductionMaterials);
		struct MetalArtifactReductionParam
		{
			bool isPriorImageExist() const;
			ArtifactReductionMaterialsPtr Materials;
			float Sigma = 1.0f;
			int MetalGrowingRadius = 1;
			int ParticleRemovalRadius = 2;
			float ExtensionRatio = 0.2f;
			float Epsilon = 0.01f;          // NMAR norm epsilon
			int PriorNoiseOpeningRadius = 2; // NMAR prior 의 air 영역 밝은 speck 잡음을 in-plane opening 으로 제거(0=off, closing 보다 먼저 수행)
			int PriorHoleClosingRadius = 3; // NMAR prior 의 아티팩트 hole 을 in-plane closing 으로 메움(0=off)
			float PriorSigma = 1.0f;        // NMAR prior 분할 전 입력 볼륨 in-plane 가우시안 스무딩(0=off, OMAR prior 미적용)
			int TraceDilateRadius = 0;      // sinogram 도메인 metal trace 마진(0=off, NMAR/LIMAR 전용)
		};


		/**
		 * @ingroup RadClass
		 * @class IFDKProgressCallback
		 * @brief Interface for monitoring progress during the CT FDK reconstruction process.
		 *
		 * @deprecated This interface is deprecated and should not be used in new implementations.
		 *             Use the updated progress monitoring system provided in the latest API instead.
		 *
		 * This interface allows users to receive updates on the progress of the FDK reconstruction.
		 * It provides intermediate progress information and an image representing the current state.
		 *
		 * @tparam T The data type of the image pixels (`float`, `RgHalf`).
		 */
		template <typename T>
		class IFDKProgressCallback {
		public:
			/**
			 * @brief Callback function to notify the progress of FDK reconstruction.
			 *
			 * @deprecated This method is part of the deprecated IFDKProgressCallback interface.
			 *             Use the updated progress monitoring system in the latest API.
			 *
			 * This function is called during the FDK reconstruction process to provide progress updates.
			 * It includes details such as the current pass, total passes, progress percentage, and an optional
			 * pointer to a 2D progress image.
			 *
			 * @param passNo The current pass number in the reconstruction process.
			 * @param numOfPass The total number of passes in the reconstruction process.
			 * @param prog The current progress as a float value (range: 0.0 to 1.0).
			 * @param progressImage A pointer to a 2D progress image (`rg::Image<T, 2>`) representing the current state.
			 *                      This parameter can be `nullptr` if no intermediate image is available.
			 */
			virtual void OnProgressImage(int passNo, int numOfPass, float prog, rg::Image<T, 2>* progressImage) = 0;

			/**
			 * @brief Virtual destructor for proper cleanup of derived classes.
			 */
			virtual ~IFDKProgressCallback() = default;
		};
	}
}

RIGELRADEX_API bool operator==(const rg::rad::PhotonStarvationCorrectionParam& lhs, const rg::rad::PhotonStarvationCorrectionParam& rhs);
inline bool operator!=(const rg::rad::PhotonStarvationCorrectionParam& lhs, const rg::rad::PhotonStarvationCorrectionParam& rhs) { return !(lhs == rhs); }

RIGELRADEX_API bool operator==(const rg::rad::MetalArtifactReductionParam& lhs, const rg::rad::MetalArtifactReductionParam& rhs);
inline bool operator!=(const rg::rad::MetalArtifactReductionParam& lhs,	const rg::rad::MetalArtifactReductionParam& rhs){	return !(lhs == rhs);}



#endif
