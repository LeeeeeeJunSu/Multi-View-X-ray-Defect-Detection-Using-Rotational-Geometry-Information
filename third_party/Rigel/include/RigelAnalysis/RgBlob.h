#pragma once
#include "RgRun.hpp"





namespace rg
{
	template <uint Dim>
	class RIGELANALYSIS_API Blob : public Object
	{
	public: 
		using Self = Blob;
		using Pointer = std::shared_ptr<Self>;
		static Pointer New(uint label = 0);
		rgClassNameMacro(Blob);

	public:
		virtual ~Blob();

	public:
		uint Dimensions() const { return Dim; }
		void clear();

	public:
		size_t numOfRuns() const;
		void addRun(const Run<Dim>& r);
		void addRun(const Index<uint, Dim>& index, int len);
		const Run<Dim>& getRun(size_t idx) const;
		size_t getIndexOf(rg::Run<Dim>& val) const;
		const std::vector<Run<Dim>>& getRuns() const;

	public:
		bool equals(const Self* val) const;
		bool equals(const Pointer val) const { return equals(val.get()); }
		Pointer copy() const;
		void merge(Pointer val);
		void sort();

	public:
		void setLabel(uint val);
		uint getLabel() const;

	public:
		size_t numOfPixels() const;

		float getPhysicalSize() const;
		void setPhysicalSize(float val);

		const Box<uint, Dim>& axisAlignedBoundingBox() const;
		void axisAlignedBoundingBox(Box<uint, Dim>& bbox);

		const Point<float, Dim>& getCentroid() const;
		void setCentroid(const Point<float, Dim>& val) const;

		const Point<float, Dim>& getPhysicalCentroid() const;
		void setPhysicalCentroid(const Point<float, Dim>& val) const;

		float getElongation() const;
		void setElongation(float val);

		float getFlatness() const;
		void setFlatness(float val);

		float getEquivalentSphereRadius() const;
		void setEquivalentSphereRadius(float val);

		float getEquivalentSpherePerimeter() const;
		void setEquivalentSpherePerimeter(float val);

		const Size<float, Dim>& getEquivalentEllipsoidDiameter() const;
		void setEquivalentEllipsoidDiameter(const Size<float, Dim>& val);

		const Vector<float, Dim>& getPrincipalMoments() const;
		void setPrincipalMoments(const Vector<float, Dim>& val);

		const Matrix<float, Dim, Dim>& getPrincipalAxes() const;
		void setPrincipalAxes(Matrix<float, Dim, Dim>& val);

		// Crofton 추정 둘레(2D: 물리 길이) / 표면적(3D: 물리 면적).
		// 2D 는 4방향, 3D 는 3직교방향 절편 기반 — 원/구는 수 % 이내, 축정렬 직사각형은
		// 2D 약 -5%, 3D 정육면체 약 -33% 과소추정(방향 수 한계)임을 유의.
		float getPerimeter() const;
		void setPerimeter(float val);

		// 2D: 4*pi*Area/P^2, 3D: sphericity = pi^(1/3)*(6V)^(2/3)/S. 원/구에서 1.
		float getCircularity() const;
		void setCircularity(float val);

		// 블롭 내부 홀(경계 미접촉 배경 성분) 통계 — rgBlobHoleFeatures 로 채움
		uint getNumOfHoles() const;
		void setNumOfHoles(uint val);

		size_t getHolePixels() const;
		void setHolePixels(size_t val);

		// holePixels / (numPixels + holePixels)
		float getHoleAreaRatio() const;

	public:
		float getMinimumValue() const;
		void setMinimumValue(float val);

		float getMaximumValue() const;
		void setMaximumValue(float val);

		const Index<uint,Dim>& getIndexOfMinimum() const;
		void setIndexOfMinimum(const Index<uint, Dim>& val);

		const Index<uint, Dim>& getIndexOfMaximum() const;
		void setIndexOfMaximum(const Index<uint, Dim>& val);

		float getMean() const;
		void setMean(float val);

		float getVariance() const;
		void setVariance(float val);
		float getStandardDeviation() const;

		float getSkewness() const;
		void setSkewness(float val);

		float getKurtosis() const;
		void setKurtosis(float val);

		// rgFeatureExtractionFilter(computeMedian=true) 로 채움
		float getMedian() const;
		void setMedian(float val);

		const Point<float,Dim>& getCenterOfGravity() const;
		void setCenterOfGravity(const Point<float, Dim>&  val);

		const Point<float, Dim>& getPhysicalCenterOfGravity() const;
		void setPhysicalCenterOfGravity(const Point<float, Dim>&  val);

		float getWeightedElongation() const;
		void setWeightedElongation(float val);

		float getWeightedFlatness() const;
		void setWeightedFlatness(float val);

		const Vector<float, Dim>& getWeightedPrincipalMoments() const;
		void setWeightedPrincipalMoments(const Vector<float, Dim>& val);

		const Matrix<float, Dim, Dim>& getWeightedPrincipalAxes() const;
		void setWeightedPrincipalAxes(Matrix<float, Dim, Dim>& val);

	protected:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		virtual void printSelf(std::wostream& os, Indent indent) const;

	private:
		Blob(uint label = 0);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	using Blob2 = Blob<2>;
	using Blob3 = Blob<3>;
	using Blob2Ptr = Blob<2>::Pointer;
	using Blob3Ptr = Blob<3>::Pointer;
}


rgRegisterSerializableClass(rg::Blob<2>, rg::Object, 1);
rgRegisterSerializableClass(rg::Blob<3>, rg::Object, 1);