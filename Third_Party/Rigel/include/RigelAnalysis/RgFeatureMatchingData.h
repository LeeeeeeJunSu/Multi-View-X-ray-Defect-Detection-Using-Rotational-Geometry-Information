#pragma once
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgArrayMap.hpp"

namespace rg
{
	class RIGELANALYSIS_API KeyPoint : public rg::Object
	{
	public:
		using Self = KeyPoint;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(KeyPoint);

	public:
		KeyPoint();
		KeyPoint(const RgPoint2f& pt, float size, float angle = -1.f, float response = 0.f, int octave = 0, int class_id = -1);
		KeyPoint(const Self& rhs);
		virtual ~KeyPoint();

	public:
		Self& operator=(const Self& rhs);
		bool operator==(const Self& rhs) const;

	public:
		const RgPoint2f& getPosition() const;
		void setPosition(const RgPoint2f& val);

		float getSize() const;
		void setSize(float val);

		float getAngle() const;
		void setAngle(float val);

		float getResponse() const;
		void setResponse(float val);

		int getOctave() const;
		void setOctave(int val);

		int getClassId() const;
		void setClassId(int val);

		void setDescriptor(const std::vector<float>& descriptor);
		std::vector<float>& getDescriptor();
		const std::vector<float>& getDescriptor() const;
		void getDescriptor(std::vector<float>& descriptor) const;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};

	using KeyPointList = rg::Collection<rg::KeyPoint>;





	class RIGELANALYSIS_API MatchDesc : public rg::Object
	{
	public:
		using Self = MatchDesc;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(MatchDesc);

	public:
		MatchDesc();
		MatchDesc(int query_idx, int train_idx, int img_idx, float distance);
		MatchDesc(int query_idx, int train_idx, float distance);
		MatchDesc(const Self& rhs);
		virtual ~MatchDesc();

	public:
		Self& operator=(const Self& rhs);
		bool operator==(const Self& rhs) const;

	public:
		int getQueryIdx() const;
		void setQueryIdx(int val);

		int getTrainIdx() const;
		void setTrainIdx(int val);

		int getImageIdx() const;
		void setImageIdx(int val);

		float getDistance() const;
		void setDistance(float val);

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};

	using MatchDescList = rg::Collection<rg::MatchDesc>;
}
