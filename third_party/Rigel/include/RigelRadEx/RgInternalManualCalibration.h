#pragma once
#include "RgRecon.h"


namespace rg
{
	namespace rad
	{

		template <typename T>
		class RIGELRADEX_API InternalManualCalibration
		{
		public:
			using Self = InternalManualCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(InternalManualCalibration);
			rgNewMacro(Self);

		public:
			/// @brief	Destructor
			virtual ~InternalManualCalibration();

		public:

			void setComputationDevices(ComputationDevicesPtr val);
			const ComputationDevicesPtr getComputationDevices() const;

			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			void setProjectionSource(IProjectionSource<T>* val);
			IProjectionSource<T>* getProjectionSource() const;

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
			/// @image latex "rad4.2_RampFilterType.png" "Ramp filter and its variations" width=0.8\textwidth
			///
			/// @param	val	The value.

			void setRampFilterType(rg::rad::RampFilterType val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets ramp filter type
			/// @image html "rad4.2_RampFilterType.png" "Ramp filter and its variations"
			/// @image latex "rad4.2_RampFilterType.png" "Ramp filter and its variations" width=0.8\textwidth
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

			void setDisplacedCenter(float val);

			void setAbsolute(bool val);

			bool getAbsolute()const;

			void setCalibrationRange(GeoCalFactor factor, float min, float max, float step);

			void setOutputList(rg::rad::VolumeList <T>* output_list);

			void setTruncationCorrectionFactor(float val);

			float getTruncationCorrectionFactor()const;

		public:
			ReconReportPtr execute(Win32Event& stopEvent);
		public:
			RgSignal<void(const rg::String& step, const float&)>& progressEvent();

		protected:
			/// Internal Use !!
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent);

		protected:
			/// @brief	Default constructor
			InternalManualCalibration();
			InternalManualCalibration(const InternalManualCalibration& rhs) = delete;
			InternalManualCalibration& operator=(const InternalManualCalibration& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;
		};



	}
}