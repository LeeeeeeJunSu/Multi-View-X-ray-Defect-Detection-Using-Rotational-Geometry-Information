#pragma once
#include "RgFDKParameter.h"
#include "RgRecon.h"
#include "RgIVolumeSink.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	T	Input pixel type (float or RgHalf)
		///							
		/// @brief	The FDK (Feldkamp-Davis-Kress) algorithm is an algorithm used to reconstruct a CT (Computed Tomography) 3D volume using X-ray images
		/// 		The FDK algorithm is widely used in medical diagnostics and finds applications in various fields where 3D image reconstruction is required.
		/// 		This class implements a highly efficient high-speed FDK (Feldkamp-Davis-Kress) reconstruction algorithm.
		/// 		Moreover, using the FDK object allows for ultra-fast processing of large-scale CT data by leveraging single or multiple GPUs.
		/// 		The FDK object supports various types of scan geometries, as shown in the following diagram
		/// 		
		/// @image html "rad4.3_ScanType.png"
		/// @image latex "rad4.3_ScanType.png" width=0.8\textwidth
		/// 	   
		/// @sa @ref Rad4_2_1 "FDK Conebeam Reconstruction"
		/// 	
		/// @sa @ref CT_Clustering "FDK Large volume reconstruction"

		template <typename T>
		class RIGELRADEX_API InternalFDK : public Recon<T>
		{
		public:
			using Self = InternalFDK;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(InternalFDK);
			rgNewMacro(Self);
			using VolumeListPtr = typename rg::rad::VolumeList<T>::Pointer;

		public:
			/// @brief	Destructor
			virtual ~InternalFDK();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets fdk weighting
			///
			/// @param	val	True to value.

			void setFDKWeighting(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets fdk weighting
			///
			/// @return	True if it succeeds, false if it fails.

			bool getFDKWeighting()const;


			///-------------------------------------------------------------------------------------------------
			/// @brief	The FDK object performs one of the key steps of the FDK algorithm, which is filtering. Filtering is performed in the frequency domain, and you can choose one of the following types of filters:
			/// 		These filters are used to shape the frequency response of the reconstructed CT volume and can affect the quality and sharpness of the resulting images.
			/// 		
			/// @image html "rad4.2_RampFilterType.png" "Ramp filter and its variations"
			/// @image latex "rad4.2_RampFilterType.png" "Ramp filter and its variations" width=1.0\textwidth
			///
			/// @param	val	The value.

			void setRampFilterType(rg::rad::RampFilterType val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets ramp filter type
			/// @image html "rad4.2_RampFilterType.png" "Ramp filter and its variations"
			/// @image latex "rad4.2_RampFilterType.png" "Ramp filter and its variations" width=1.0\textwidth
			/// @return	The ramp filter type.

			rg::rad::RampFilterType getRampFilterType()const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	When generating a ramp filter in the frequency domain, you can set the cutoff frequency value \
			/// 		to filter the high-frequency components. The default value of 1 creates the filter with its 
			/// 		original shape, and as the value approaches 0, it filters more of the high-frequency components.
			///
			/// @param	val	The value.

			void setRampFilterCutoffFrequency(float val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets ramp filter cutoff frequency
			///
			/// @return	The ramp filter cutoff frequency.

			float getRampFilterCutoffFrequency()const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets the option for whether or not the short scan is enabled.
			///
			/// @param	val	To enable the short scan, set it to true. Otherwise, set it to false.
			/// @sa @ref SubSecShortScan "Short Scan"
			void setShortScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets short scan
			///
			/// @return	It returns true if the short scan is enabled, and false otherwise.
			/// @sa @ref SubSecShortScan "Short Scan"
			bool getShortScan()const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets the option for whether or not the offset scan is enabled.
			///
			/// @param	val	To enable the offset scan, set it to true. Otherwise, set it to false.
			/// @sa @ref SubSecOffsetScan "Offset Scan"

			void setOffsetScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets offset scan
			///
			/// @return	It returns true if the offset scan is enabled, and false otherwise.
			/// @sa @ref SubSecOffsetScan "Offset Scan"
			bool getOffsetScan()const;


			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets the option for whether or not the local scan is enabled.
			///
			/// @param	val	To enable the local scan, set it to true. Otherwise, set it to false.
			/// @sa @ref SubSecLocalScan "Local Scan"

			void setLocalScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets local scan
			///
			/// @return	It returns true if the local scan is enabled, and false otherwise.
			/// @sa @ref SubSecLocalScan "Local Scan"

			bool getLocalScan()const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns whether the mandatory positivity setting is enabled
			///
			/// @return	True if it is true, false if it is not.

			bool getForcePositivity();

			///-------------------------------------------------------------------------------------------------
			/// @brief	It sets all values below 0 to 0.
			///
			/// @param	val	To enable this option, set it to true. Otherwise, set it to false.

			void setForcePositivity(bool val);

			void setOutputProjection(rg::Image<T, 3>* val);

			void registerProgressImageCallback(IFDKProgressCallback<T>* callback);

			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor()const;

			void setBackprojectionAlgorithm(const BackprojectionAlgorithmConstants& algorithm);
			BackprojectionAlgorithmConstants getBackprojectionAlgorithm()const;

			void setNlbpParam(const rg::rad::NonLinearBackprojectionParam& val, VolumeListPtr refHostVolume);

			bool getShowExtraFOV() const;
			void setShowExtraFOV(bool v);

			void setBackprojectionType(BackprojectionMethodType val);
			BackprojectionMethodType getBackprojectionType() const;

			// 재구성 설정 파라미터 일괄 set/get (개별 setter 와 동일 필드를 다룬다).
			void setFdkParameter(const FDKParameter& val);
			FDKParameter getFdkParameter() const;

		protected:
			/// Internal Use !!
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			/// @brief	Default constructor
			InternalFDK();
			InternalFDK(const InternalFDK& rhs) = delete;
			InternalFDK& operator=(const InternalFDK& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
