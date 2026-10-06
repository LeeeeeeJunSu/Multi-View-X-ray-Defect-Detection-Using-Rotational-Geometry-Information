#pragma once
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgArrayMap.hpp"
#include "RigelCore/RgStatistics.hpp"

namespace rg
{
	rgPointerDeclaration(StatisticItems);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      StatisticItems
	///
	/// @brief      Represents a collection of statistical data points.
	///
	/// @details    This class provides functionality for managing and analyzing a collection 
	///             of floating-point values, including calculating basic statistics such as 
	///             mean, standard deviation, minimum, and maximum values.

	class RIGELLEARNINGCOMMON_API StatisticItems : public rg::Collection<float>
	{
	public:
		using Self = StatisticItems;
		rgClassNameMacro(StatisticItems);
		rgNewVariadicMacro(Self);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Default constructor for StatisticItems.
		StatisticItems(void) {}


		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for StatisticItems.
		virtual ~StatisticItems(void) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Calculates the statistical properties (mean, standard deviation, etc.) for the 
		///             current collection of values.
		void calculate();

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Property to access the mean of the collection.
		/// @see        getMean
		__declspec(property(get = getMean, put = setMean)) float Mean;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the mean value of the collection.
		/// @return     The mean of the collection.
		float getMean() const { return m_mean; }
		void setMean(float val) { m_mean = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Property to access the standard deviation of the collection.
		/// @see        getStddev
		__declspec(property(get = getStddev, put = setStddev)) float Stddev;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the standard deviation of the collection.
		/// @return     The standard deviation of the collection.
		float getStddev() const { return m_stddev; }
		void setStddev(float val) { m_stddev = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Property to access the minimum value in the collection.
		/// @see        getMin
		__declspec(property(get = getMin, put = setMin)) float Min;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the minimum value in the collection.
		/// @return     The minimum value in the collection.
		float getMin() const { return m_min; }
		void setMin(float val) { m_min = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Property to access the maximum value in the collection.
		/// @see        getMax
		__declspec(property(get = getMax, put = setMax)) float Max;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the maximum value in the collection.
		/// @return     The maximum value in the collection.
		float getMax() const { return m_max; }
		void setMax(float val) { m_max = val; }

		std::ostream& print(std::ostream& os = std::cout) const;

	private:
		float m_mean = 0.f;
		float m_stddev = 0.f;
		float m_min = 0.f;
		float m_max = 0.f;
	};




	rgPointerDeclaration(TrainingStatistics);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      TrainingStatistics
	///
	/// @brief      Represents statistical data collected during training.
	///
	/// @details    This class provides a structure to store and manage various statistics 
	///             generated during the training process, such as elapsed time, learning 
	///             rate, and epoch information. Additionally, it supports retrieving 
	///             custom statistical items and merging data from multiple statistics objects.

	class RIGELLEARNINGCOMMON_API TrainingStatistics : public rg::Object
	{
	public:
		using Self = TrainingStatistics;
		rgClassNameMacro(TrainingStatistics);
		rgNewMacro(Self);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Default constructor for TrainingStatistics.
		TrainingStatistics(void) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for TrainingStatistics.
		virtual ~TrainingStatistics(void) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Calculates the current training statistics based on the collected data.
		void calculate();

	public:
		__declspec(property(put = setElapsedSeconds, get = getElapsedSeconds)) float ElapsedSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the elapsed time in seconds for the current training session.
		/// @param      val   The elapsed time to set.
		void setElapsedSeconds(float val) { m_elapsed_time = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the elapsed time in seconds for the current training session.
		/// @return     The current elapsed time in seconds.
		float getElapsedSeconds() const { return m_elapsed_time; }

		__declspec(property(put = setLearningRate, get = getLearningRate)) double LearningRate;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the current learning rate.
		/// @param      val   The learning rate to set.
		void setLearningRate(double val) { m_learning_rate = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the current learning rate.
		/// @return     The current learning rate.
		double getLearningRate() const { return m_learning_rate; }

		__declspec(property(put = setEpochIndex, get = getEpochIndex)) size_t EpochIndex;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the current epoch index in the training process.
		/// @param      val   The epoch index to set.
		void setEpochIndex(size_t val) { m_epochIdx = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the current epoch index in the training process.
		/// @return     The current epoch index.
		size_t getEpochIndex() const { return m_epochIdx; }

		__declspec(property(put = setNumberOfEpoch, get = getNumberOfEpoch)) size_t NumOfEpoch;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the number of epochs in the training process.
		/// @param      val   The number of epochs.
		void setNumberOfEpoch(size_t val) { m_num_epoch = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the number of epochs in the training process.
		/// @return     The number of epochs.
		size_t getNumberOfEpoch() const { return m_num_epoch; }

		__declspec(property(put = setNumTrainedEpoch, get = getNumTrainedEpoch)) size_t NumTrainedEpoch;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the total number of epochs that have been trained.
		/// @param      val   The number of trained epochs to set.
		void setNumTrainedEpoch(size_t val) { m_num_trained_epoch = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the total number of epochs that have been trained.
		/// @return     The current number of trained epochs.
		size_t getNumTrainedEpoch() const { return m_num_trained_epoch; }

		__declspec(property(put = setCheckpointPath, get = getCheckpointPath)) const rg::String& CheckpointPath;
		void setCheckpointPath(const rg::String& path) { m_ckpt_path = path; }
		const rg::String& getCheckpointPath() const { return m_ckpt_path; }

		__declspec(property(put = setInferenceModelPath, get = getInferenceModelPath)) const rg::String& InferModelPath;
		void setInferenceModelPath(const rg::String& path) { m_infer_model_path = path; }
		const rg::String& getInferenceModelPath() const { return m_infer_model_path; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Checks if a statistics item exists with the specified name.
		/// @param      name  The name of the statistics item.
		/// @return     `true` if the item exists, `false` otherwise.
		bool contains(const rg::String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Returns the number of statistics items stored in the class.
		/// @return     The size of the statistics collection.
		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves the name of the statistics item at the specified index.
		/// @param      idx   The index of the statistics item.
		/// @return     The name of the statistics item.
		rg::String getItemName(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves the sorted metric name list.
		/// @return     The sorted metric name list.
		std::vector<rg::String> getMetricNames() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves the statistics item at the specified index.
		/// @param      idx   The index of the statistics item.
		/// @return     The statistics item at the specified index.
		rg::StatisticItemsPtr getItem(size_t idx);
		rg::StatisticItemsConstPtr getItem(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Retrieves the statistics item by name.
		/// @param      name  The name of the statistics item.
		/// @return     The statistics item with the specified name.
		rg::StatisticItemsPtr getItem(const rg::String& name);
		rg::StatisticItemsConstPtr getItem(const rg::String& name) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Merges the statistics from another `TrainingStatistics` object.
		/// @param      rhs   The other `TrainingStatistics` object to merge from.
		/// @param      calc  If true, the statistics will be recalculated after merging.
		void merge(const TrainingStatistics* rhs, bool calc = true);

		std::ostream& print(std::ostream& os = std::cout) const;

	private:
		float m_elapsed_time = 0.f;
		double m_learning_rate = 0;
		size_t m_epochIdx = 0;
		size_t m_num_epoch = 0;
		size_t m_num_trained_epoch = 0;
		rg::String m_ckpt_path;
		rg::String m_infer_model_path;
		mutable rg::ArrayMap<rg::String, rg::StatisticItemsPtr> m_mapStatistics;
	};
}

RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::StatisticItems& val);
RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::StatisticItems* val);
RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::TrainingStatistics& val);
RIGELLEARNINGCOMMON_API std::ostream& operator<<(std::ostream& os, const rg::TrainingStatistics* val);
