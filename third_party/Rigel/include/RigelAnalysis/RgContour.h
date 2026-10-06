#pragma once



namespace rg
{
	rgPointerDeclaration(Contour);

	class RIGELANALYSIS_API Contour : public Object
	{
	public:
		using Self = Contour;
		using Pointer = std::shared_ptr<Self>;
		using PointList = std::vector<RgPoint2i>;
		rgNewMacro(Self);
		rgClassNameMacro(Contour);

	public:
		virtual ~Contour();

	public:
		void setLabel(uint val);
		uint getLabel() const;

		const PointList& getBoundary() const;
		PointList& getBoundary();

		const PointList& getHole(uint idx) const;
		size_t numOfHoles() const { return m_holes.size(); }

	public:
		friend class FindContours;
		PointList& addHole();
		void addHole(PointList&& pts);

	private:
		Contour();

	private:
		uint m_label;
		PointList m_boundary;
		std::vector<PointList> m_holes;
	};
}
