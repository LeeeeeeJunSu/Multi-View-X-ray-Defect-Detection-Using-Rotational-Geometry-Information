#pragma once

namespace rg
{
	namespace rad
	{

		template <typename T>
		class RIGELRADEX_API PreviewManualGeometryCalibrationResult : public Object
		{
		public:
			using Self = PreviewManualGeometryCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewManualGeometryCalibrationResult);
			static Pointer New(float valMin, float valMax, float valStep);

		public:
			using ImageType = Image<T, 3>;
			using ImagePtr = typename Image<T, 3>::Pointer;

			struct imageSet
			{
				imageSet() {}
				imageSet(ImagePtr _xy, ImagePtr _xz, ImagePtr _yz) : xy(_xy), xz(_xz), yz(_yz) {}
				ImagePtr xy;
				ImagePtr xz;
				ImagePtr yz;
			};
		public:
			virtual ~PreviewManualGeometryCalibrationResult();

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
			void add(imageSet imageset, float value, float measure = NAN);

			size_t size() const { return previews.size(); }

			float getValue(size_t idx)  const { return values[idx]; }

			float getMeasure(size_t idx) const { return measures[idx]; }

			void setMeasure(size_t idx, float val);

			std::vector<imageSet>& getPreviews() { return previews; }

			void write(const String& dir) const;

		protected:
			PreviewManualGeometryCalibrationResult();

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
			std::vector<imageSet> previews;
		};


	}
}