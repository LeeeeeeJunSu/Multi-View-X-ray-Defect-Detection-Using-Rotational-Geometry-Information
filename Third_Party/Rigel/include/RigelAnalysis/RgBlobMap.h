#pragma once
#include "RigelCore/RgImageBase.h"
#include "RgBlob.h"


namespace rg
{
	template <uint Dim>
	class RIGELANALYSIS_API BlobMap : public ImageBase<Dim>
	{
	public:
		using Self = BlobMap;
		using SuperClass = ImageBase<Dim>;
		using Pointer = std::shared_ptr<Self>;
		using BlobPtr = typename Blob<Dim>::Pointer;
		using SizeType = SuperClass::SizeType;
		rgNewMacro(Self);
		rgClassNameMacro(BlobMap);

	public:
		BlobMap();
		virtual ~BlobMap();

	public:
		void setSize(const SizeType& val);
		size_t numOfBlobs() const;
		size_t numOfRuns() const;
		const BlobPtr getBlobAt(size_t idx) const;

		BlobPtr getBlob(uint label, bool createIfNotExits);
		void add(BlobPtr val, bool throwIfExist = false);
		void remove(BlobPtr val);
		void remove(uint label);
		void removeAt(size_t idx);
		void clear();
		bool contains(uint label) const;

	public:
		Pointer copy() const;
		bool equals(Self* val) const;
		bool equals(Pointer val) const { return equals(val.get()); }

	protected:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		virtual void printSelf(std::wostream& os, Indent indent) const;


	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};


	using BlobMap2 = BlobMap<2>;
	using BlobMap3 = BlobMap<3>;
	using BlobMap2Ptr = BlobMap<2>::Pointer;
	using BlobMap3Ptr = BlobMap<3>::Pointer;
}


rgRegisterSerializableClass(rg::BlobMap<2>, rg::ImageBase<2>, 0);
rgRegisterSerializableClass(rg::BlobMap<3>, rg::ImageBase<3>, 0);
