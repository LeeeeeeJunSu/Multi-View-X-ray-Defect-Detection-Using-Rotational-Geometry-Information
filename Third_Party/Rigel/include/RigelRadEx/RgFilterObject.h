#pragma once

namespace rg
{
	rgPointerDeclaration(FilterObject);

	class RIGELRADEX_API FilterObject : public Object
	{
	public:
		using Self = FilterObject;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FilterObject);

	public:
		FilterObject();
		virtual ~FilterObject();

	public:
		virtual void setComputationDevices(ComputationDevicesPtr val);
		const ComputationDevicesPtr getComputationDevices() const;
		size_t getAmountOfComputation() const;
		void setAmountOfComputation(size_t val);

	public:
		virtual void execute(Win32Event& stopEvent) = 0;

	public:
		RgSignal<void(const rg::String& step, const float&)>& progressEvent();

	protected:
		RgSignal<void(const rg::String& step, const float&)> m_progressEvent;
		ComputationDevicesPtr m_devices;
		size_t m_amountOfComputation;
	};




	rgPointerDeclaration(FilterGroup);

	class RIGELRADEX_API FilterGroup : public FilterObject
	{
	public:
		using Self = FilterGroup;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FilterGroup);
		rgNewMacro(Self);

	public:
		FilterGroup();
		virtual ~FilterGroup();

	public:
		size_t size() const { return m_filters.size(); }
		void addFilterObject(FilterObjectPtr val);
		void clear() { m_filters.clear(); }
		
	public:
		void execute(Win32Event& stopEvent) override;

	protected:
		std::vector<FilterObjectPtr> m_filters;
	};

}
