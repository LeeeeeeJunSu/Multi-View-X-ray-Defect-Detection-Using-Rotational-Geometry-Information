#pragma once
#include "RgLearningDef.h"
#include "RgLearningType.h"

namespace rg
{
	rgPointerDeclaration(TrainingResult);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      TrainingResult
	/// @brief      A class that holds the results of a training session, including loss values, scores, 
	///             and various statistics for the training process.
	/// @details    This class provides functionality for managing and accessing the results from a training
	///             session. It includes methods to store and retrieve results for each training iteration
	///             and epoch, as well as track additional information such as the evaluation score, elapsed
	///             time, and more. This is useful for monitoring the progress of training and evaluating the
	///             performance of the model. The class allows adding arbitrary result data and retrieving it by key.
	///             Additionally, it can store results in image format and access them as images of a specific type.

	class RIGELLEARNINGCOMMON_API TrainingResult : public rg::Object
	{
	public:
		using Self = TrainingResult;
		rgClassNameMacro(TrainingResult);
		rgNewMacro(Self);

	public:
		__declspec(property(put = setTrainingMode, get = getTrainingMode)) TrainingMode TrainingMode;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the training mode.
		/// @param      mode   The training mode to set.
		void setTrainingMode(rg::TrainingMode mode) { m_mode = mode; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the current training mode.
		/// @return     The current training mode.
		rg::TrainingMode getTrainingMode() const { return m_mode; }

		__declspec(property(put = setCurrentEpoch, get = getCurrentEpoch)) size_t CurrentEpoch;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the current epoch in the training process.
		/// @param      val    The epoch value to set.
		void setCurrentEpoch(size_t val) { m_curEpoch = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the current epoch in the training process.
		/// @return     The current epoch.
		size_t getCurrentEpoch() const { return m_curEpoch; }

		__declspec(property(put = setNumOfEpochs, get = getNumOfEpochs)) size_t NumOfEpochs;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the number of epochs in the training process.
		/// @param      val    The number of epoch value to set.
		void setNumOfEpochs(size_t val) { m_numEpochs = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the number of epochs in the training process.
		/// @return     The number of epochs.
		size_t getNumOfEpochs() const { return m_numEpochs; }

		__declspec(property(put = setNumberOfIteration, get = getNumberOfIteration)) size_t NumOfIteration;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the number of iterations in the training process.
		/// @param      val    The number of iterations to set.
		void setNumberOfIteration(size_t val) { m_numIteration = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the number of iterations in the training process.
		/// @return     The number of iterations.
		size_t getNumberOfIteration() const { return m_numIteration; }

		__declspec(property(put = setCurrentIteration, get = getCurrentIteration)) size_t CurrentIteration;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the current iteration in the training process.
		/// @param      val    The iteration value to set.
		void setCurrentIteration(size_t val) { m_curIter = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the current iteration in the training process.
		/// @return     The current iteration.
		size_t getCurrentIteration() const { return m_curIter; }

		__declspec(property(put = setNumOfBatches, get = getNumOfBatches)) size_t NumOfBatches;
		void setNumOfBatches(size_t val) { m_numBatches = val; }
		size_t getNumOfBatches() const { return m_numBatches; }

		__declspec(property(put = setElapsedSeconds, get = getElapsedSeconds)) float ElapsedSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the elapsed time in seconds for the training process.
		/// @param      val    The elapsed time value to set.
		void setElapsedSeconds(float val) { m_elapsed_time = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the elapsed time in seconds for the training process.
		/// @return     The elapsed time in seconds.
		float getElapsedSeconds() const { return m_elapsed_time; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets a scalar metric value by name.
		/// @param      key   The metric name.
		/// @param      val   The metric value.
		void setMetric(const rg::String& key, double val)
		{
			if (double* metric = m_metric_map.find(key))
				*metric = val;
			else
				m_metric_map.add(key, val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets a scalar metric value by name.
		/// @param      key          The metric name.
		/// @param      default_val  The value returned when the metric does not exist.
		/// @return     The metric value or the default value.
		double getMetric(const rg::String& key, double default_val = 0.) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Checks whether the metric map contains the given metric key.
		/// @param      key   The metric name.
		/// @return     True if the metric exists, otherwise false.
		bool containsMetric(const rg::String& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the number of stored scalar metrics.
		/// @return     The number of stored scalar metrics.
		size_t getNumberOfMetrics() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the metric name at the given index.
		/// @param      idx   The metric index.
		/// @return     The metric name.
		rg::String getMetricName(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets all metric names in sorted order.
		/// @return     The sorted metric name list.
		std::vector<rg::String> getMetricNames() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Adds result data associated with a key to the result map.
		/// @param      key   The key for the result data.
		/// @param      data  The result data to be added.
		void addResultData(const rg::String& key, const rg::ObjectPtr& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves result data by its key and index.
		/// @param      key   The key of the result data.
		/// @param      idx   The index of the result data.
		/// @return     The result data if found, otherwise nullptr.
		rg::ObjectPtr getResultData(const rg::String& key, size_t idx = 0) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Checks if the result map contains a given key.
		/// @param      key   The key to search for in the result map.
		/// @return     True if the key exists in the result map, otherwise false.
		bool containsKey(const rg::String& key) const { return m_result_map.containsKey(key); }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the total number of results stored in the result map.
		/// @return     The total number of results.
		size_t getNumberOfResults() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves the key for the result data at the specified index.
		/// @param      idx   The index of the result data.
		/// @return     The key of the result data at the specified index.
		rg::String getResultKey(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the total number of result data entries associated with a given key.
		/// @param      key   The key of the result data.
		/// @return     The number of result data associated with the key.
		size_t getNumberOfResultData(const rg::String& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves result data as an image of type T.
		/// @tparam	T  	Generic type parameter for image.
		/// @param      key   The key of the result data.
		/// @param      idx   The index of the result data.
		/// @return     A pointer to the result data as an image, or nullptr if not found or invalid.
		template<typename T>
		typename rg::Image<T, 2>::Pointer getResultDataAsImage(const rg::String& key, size_t idx = 0) const
		{
			auto result_obj = getResultData(key, idx);
			auto result_image = std::dynamic_pointer_cast<rg::Image<T, 2>>(result_obj);
			return result_image;
		}

	private:
		rg::TrainingMode m_mode = TrainingMode::Training;
		size_t m_curEpoch = 0;
		size_t m_numEpochs = 0;
		size_t m_numIteration = 0;
		size_t m_curIter = 0;
		size_t m_numBatches = 1;
		float m_elapsed_time = 0.f;
		rg::ArrayMap<rg::String, double> m_metric_map;
		InferenceOutType m_result_map;
	};
}

RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::TrainingResult& val);

RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::TrainingResult* val);
