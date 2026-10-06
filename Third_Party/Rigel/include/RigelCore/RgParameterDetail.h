///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgParameterDetail.h

#pragma once



namespace rg
{
	rgPointerDeclaration(ParameterDetail);
	class RIGELCORE_API ParameterDetail : public Object
	{
	public:
		ParameterDetail() {}
		virtual ~ParameterDetail() {}

		virtual ParameterDetailPtr copyBase() const = 0;
		virtual bool equalBase(ParameterDetail* rhs) const = 0;


	protected:
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const {}
		template <typename InputArchive>
		void load(InputArchive& archive, const uint version) {}
	};




	rgPointerDeclaration(ParameterDetailDefaults);
	class RIGELCORE_API ParameterDetailDefaults : public ParameterDetail
	{
	public:
		using Self = ParameterDetailDefaults;
		using Pointer = ParameterDetailDefaultsPtr;
		rgNewMacro(Self);

		ParameterDetailDefaults();
		virtual ~ParameterDetailDefaults();
		virtual ParameterDetailPtr copyBase() const;
		virtual bool equalBase(ParameterDetail* rhs) const;

		Pointer copy() const;

		bool equals(Self* rhs) const;

	protected:
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const{}

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version){}
	};







	rgPointerDeclaration(ParameterDetailFile);
	class RIGELCORE_API ParameterDetailFile : public ParameterDetail
	{
	public:
		using Self = ParameterDetailFile;
		using Pointer = ParameterDetailFilePtr;
		rgNewMacro(Self);

		ParameterDetailFile();
		virtual ~ParameterDetailFile();
		virtual ParameterDetailPtr copyBase() const;
		virtual bool equalBase(ParameterDetail* rhs) const;

	public:
		struct FilterExtensionGroup
		{
			FilterExtensionGroup() {}
			FilterExtensionGroup(const wchar_t* name, std::initializer_list<const wchar_t*> extensions)
				: Name(name), Extensions(extensions) {
			}
			const wchar_t* Name = L"";
			std::initializer_list<const wchar_t*> Extensions;
		};

		// Builds a file-dialog filter string from extension groups.
		// The default delimiter '|' matches BCG/MFC filter strings; pass L'\0' for raw OPENFILENAMEW filters.
		static rg::String MakeFilterStr(std::initializer_list<FilterExtensionGroup> extensionGroups, wchar_t filterSeparator = L'|');

		Pointer copy() const;

		bool equals(Self* rhs) const;

		rg::String getDefaultExt() const;
		void setDefaultExt(rg::String val);

		rg::String getFilterStr() const;
		void setFilterStr(rg::String val);

	protected:
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const {
			archive & rgMakeNvp2("defaultExt", m_defaultExt);
			archive & rgMakeNvp2("filterStr", m_filterStr);
		}
		template <typename InputArchive>
		void load(InputArchive& archive, const uint version) {
			archive & rgMakeNvp2("defaultExt", m_defaultExt);
			archive & rgMakeNvp2("filterStr", m_filterStr);
		}
	private:
		String m_defaultExt;
		String m_filterStr;
	};


	rgPointerDeclaration(ParameterDetailFolder);
	class RIGELCORE_API ParameterDetailFolder : public ParameterDetail
	{
	public:
		using Self = ParameterDetailFolder;
		using Pointer = ParameterDetailFolderPtr;
		rgNewMacro(Self);

		ParameterDetailFolder();
		virtual ~ParameterDetailFolder();
		virtual ParameterDetailPtr copyBase() const;

		virtual bool equalBase(ParameterDetail* rhs) const;

		Pointer copy() const;
		bool equals(Self* rhs) const;

	protected:
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const {}
		template <typename InputArchive>
		void load(InputArchive& archive, const uint version) {}
	};



	template <typename T>
	class RIGELCORE_API ParameterDetailSlider : public ParameterDetail
	{
	public:
		using Self = ParameterDetailSlider;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);

		ParameterDetailSlider();
		virtual ~ParameterDetailSlider();
		virtual ParameterDetailPtr copyBase() const;

		virtual bool equalBase(ParameterDetail* rhs) const;

		Pointer copy() const;

		bool equals(Self* rhs) const;

		T getLineSize() const;
		void setLineSize(T val);

		T getPageSize() const;
		void setPageSize(T val);

	protected:
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const {
			archive & rgMakeNvp2("lineSize", m_lineSize);
			archive & rgMakeNvp2("pageSize", m_pageSize);
		}
		template <typename InputArchive>
		void load(InputArchive& archive, const uint version) {
			archive & rgMakeNvp2("lineSize", m_lineSize);
			archive & rgMakeNvp2("pageSize", m_pageSize);
		}

	protected:
		T m_lineSize;
		T m_pageSize;
	};


	using ParameterDetailSliderInt = ParameterDetailSlider<int>;
	using ParameterDetailSliderFloat = ParameterDetailSlider<float>;

	using ParameterDetailSliderIntPtr = ParameterDetailSlider<int>::Pointer;
	using ParameterDetailSliderFloatPtr = ParameterDetailSlider<float>::Pointer;




	enum class DateTimeDetail {Date, Time, DateTime};
	rgPointerDeclaration(ParameterDetailDateTime);
	class RIGELCORE_API ParameterDetailDateTime : public ParameterDetail
	{
	public:
		using Self = ParameterDetailDateTime;
		using Pointer = ParameterDetailDateTimePtr;
		rgNewMacro(Self);
		static Pointer New(DateTimeDetail option);

	public:
		virtual ~ParameterDetailDateTime();

	public:
		virtual ParameterDetailPtr copyBase() const;
		virtual bool equalBase(ParameterDetail* rhs) const;
		Pointer copy() const;
		bool equals(Self* rhs) const;

	public:
		DateTimeDetail getOption() const;
		void setOption(DateTimeDetail val);

	protected:
		ParameterDetailDateTime(DateTimeDetail val = DateTimeDetail::Date);
		friend class cereal::access;
		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const {}
		template <typename InputArchive>
		void load(InputArchive& archive, const uint version) {}
		DateTimeDetail m_option;
	};
}

rgRegisterSerializableClass(rg::ParameterDetailDefaults, rg::ParameterDetail, 0);
rgRegisterSerializableClass(rg::ParameterDetailFile, rg::ParameterDetail, 0);
rgRegisterSerializableClass(rg::ParameterDetailFolder, rg::ParameterDetail, 0);
rgRegisterSerializableClass(rg::ParameterDetailSlider<int>, rg::ParameterDetail, 0);
rgRegisterSerializableClass(rg::ParameterDetailSlider<float>, rg::ParameterDetail, 0);
