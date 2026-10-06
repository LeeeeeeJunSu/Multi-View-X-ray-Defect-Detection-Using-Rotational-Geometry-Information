#pragma once



namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRAD_API Preview : public Object
		{
		public:
			using Self = Preview;
			using Pointer = std::shared_ptr<Self>;
			using ConstPointer = std::shared_ptr<const Self>;
			rgClassNameMacro(Preview);
			rgNewMacro(Self);
			static Pointer New(float valMin, float valMax, float valStep);

		public:
			using ImageType = Image<T, Dim>;
			using ImagePtr = typename Image<T, Dim>::Pointer;

		public:
			virtual ~Preview();

		public:
			float getValueStep() const;
			void setValueStep(float val);

			float getValueMin() const;
			void setValueMin(float val);

			float getValueMax() const;
			void setValueMax(float val);

			float getOptimalValue() const;
			void findOptimal();
			void clear();

		public:
			void add(ImagePtr image, float value, float measure = NAN);

			size_t size() const { return previews.size(); }

			float getValue(size_t idx)  const { return values[idx]; }

			float getMeasure(size_t idx) const { return measures[idx]; }

			void setMeasure(size_t idx, float val);

			std::vector<ImagePtr>& getPreviews() { return previews; }

			void write(const String& dir) const;

		protected:
			Preview();

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			float value_min;
			float value_max;
			float value_step;
			float optimal_val;
			float optimal_measure;
			std::vector<float> values;
			std::vector<float> measures;
			std::vector<ImagePtr> previews;
		};




		template <typename T, uint Dim>
		class RIGELRAD_API PreviewTable : public Object
		{
		public:
			using Self = PreviewTable;
			using Pointer = std::shared_ptr<Self>;
			using ConstPointer = std::shared_ptr<const Self>;
			rgClassNameMacro(PreviewTable);

			static Pointer New(
				float valMin1, float valMax1, uint numPreview1, 
				float valMin2, float valMax2, uint numPreview2);

		public:
			using ImageType = Image<T, Dim>;
			using ImagePtr = typename Image<T, Dim>::Pointer;

		public:
			virtual ~PreviewTable();

		public:
			float getValueMin(int itemID) const;
			float getValueMax(int itemID) const;
			void clear();

		public:
			float getValue(int itemID, int idx) { return values[itemID][idx]; }

			size_t numOfPreviews(int itemID) const { return values[itemID].size(); }

			void setPreviewImage(int idx1, int idx2, ImagePtr image){previews[idx1][idx2] = image;}
			ImagePtr getPreviewImage(int idx1, int idx2) const { return previews[idx1][idx2]; }

			std::vector<std::vector<ImagePtr>>& getPreviews() { return previews; }

			void write(const String& dir) const;

		protected:
			PreviewTable(float valMin1, float valMax1, uint numPreview1,
						float valMin2, float valMax2, uint numPreview2);

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			float value_min[2];
			float value_max[2];
			std::vector<float> values[2];
			std::vector<std::vector<ImagePtr>> previews;
		};
	}
}

using Preview2f = rg::rad::Preview<float, 2>;
using Preview3f = rg::rad::Preview<float, 3>;
using Preview2fPtr = typename rg::rad::Preview<float, 2>::Pointer;
using Preview3fPtr = typename rg::rad::Preview<float, 3>::Pointer;
