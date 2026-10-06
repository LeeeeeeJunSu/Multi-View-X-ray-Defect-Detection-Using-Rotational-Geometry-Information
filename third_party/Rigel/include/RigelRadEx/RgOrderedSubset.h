#pragma once



namespace rg
{
	namespace rad
	{
		enum class SubsetStrategy {Random, Sequential, Periodic};

		class RIGELRADEX_API OrderedSubset : public rg::Object
		{
		public:
			OrderedSubset();

			OrderedSubset(int numOfProjection, int numOfSubset, SubsetStrategy strategy, bool includeOppositeProjection);

			OrderedSubset(const OrderedSubset& subset);

			OrderedSubset& operator=(const OrderedSubset& subset);


		public:
			void init(int numOfProjection, int numOfSubset, SubsetStrategy strategy, bool includeOppositeProjection);

			void clear();

			const std::vector<int>& getSubset(int subsetID) const;

			static std::vector<int> getSubset(const std::vector<int>& idx_list, int subset_size, int subset_idx);

			void printSelf(std::wostream& os, rg::Indent indent) const override;

		public:
			int NumOfProjection;
			int NumOfSubset;
			int NumOfProjectionsPerSubset;

		private:
			std::vector<std::vector<int>> Subsets;
			bool m_randomShuffle;
			bool m_oppositeProj;
			SubsetStrategy m_strategy;
		};



		/**
		 * @ingroup RadFunction
		 * @brief OrderedSubset 객체를 생성합니다.
		 *
		 * 반복적 재구성에 사용되는 OrderedSubset 객체를 생성하여 반환합니다. 이 객체는 Subset 기반 알고리즘에서
		 * 투영 데이터를 나누어 사용할 수 있도록 서브셋 정보를 포함하고 있으며, GPU 메모리 상황에 따라 유동적으로
		 * 설정됩니다.
		 *
		 * @param devs 사용 가능한 GPU 장치 정보를 담고 있는 객체입니다. 각 장치의 가용 메모리 정보도 포함되어 있습니다.
		 * @param compuationMemroyRatio 사용할 GPU 메모리 비율(0~1)입니다. 전체 가용 메모리 중 이 비율만큼 Subset
		 *        데이터를 위한 투영 메모리로 할당됩니다.
		 * @param projInfo 투영 이미지의 크기 및 전체 장수 등 메타정보가 담긴 객체입니다.
		 * @param requestedNumOfSubset 사용자 요청 서브셋 개수입니다. 다만 실제 생성되는 서브셋 개수는 메모리 상황에 따라
		 *        이보다 많을 수도 있습니다.
		 *
		 * @return 생성된 OrderedSubset 객체
		 */
		RIGELRADEX_API OrderedSubset createSubsetObject(ComputationDevicesPtr devs, float compuationMemroyRatio, rg::ImageInfo<3>* projInfo, int requestedNumOfSubset, int BytesOfPixel, SubsetStrategy strategy = SubsetStrategy::Periodic);
	}	
}