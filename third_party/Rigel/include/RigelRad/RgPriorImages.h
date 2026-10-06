#pragma once






namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(PriorImage);

		class RIGELRAD_API PriorImage : public Object
		{
		public:
			using Self = PriorImage;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PriorImage);
			static Pointer New(rg::ImageInfo<3>::Pointer info) { return Pointer(new Self(info)); }

		public:
			virtual ~PriorImage();

		public:
			void addLabel(int labelID, rg::String name, RgImage3bPtr img, float mu, float mu_range = 0.0f, bool fixed_mu = true);
			int numOfLabels() const;
			int indexOf(const String& labelName) const;
			

			RgImage3bPtr getMaskImageByIndex(int idx) const;
			float getAttenuationValueByIndex(int idx) const;
			rg::float2 getAttenuationRangeByIndex(int idx) const;
			rg::String getLabelNameByIndex(int idx) const;
			uchar getLabelIDByIndex(int idx) const;

			RgImage3bPtr getMaskImageByLabel(uchar lbl) const;
			float getAttenuationValueByLabel(uchar lbl) const;
			rg::float2 getAttenuationRangeByLabel(uchar lbl) const;
			rg::String getLabelNameByLabel(uchar lbl) const;

			void updateMu(int idx, float mu);
			void updateMuRange(int idx, float mu_range);
			bool fixedMu(int idx) const;
			bool fixedMu(const String& labelName) const;

		public:
			RgImage3bPtr getLabelImage() const;
			RgImage3fPtr createPriorImage() const;
			rg::ImageInfo<3>::Pointer getImageInfo() const;
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			PriorImage(rg::ImageInfo<3>::Pointer info);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;			
		};
	}
}