#pragma once
#include "RigelCore/RgStream.h"
#include "RigelCore/RgMemoryManager.h"
#include "RigelCore/RgDicomTag.h"
#include "RigelCore/RgTime.h"
#include "RigelCore/RgThread.hpp"
#include "RigelCore/RgSignal.hpp"





namespace rg
{
	template <typename T>
	class RIGELCORE_API ImageFileSequenceWriter
	{
	public:
		ImageFileSequenceWriter();
	
		~ImageFileSequenceWriter();

	public:
		void write(const rg::String& nameTemplate, rg::Image<T, 3>* img, rg::Win32Event& stopEvent);

		void setStartIndex(const int& val);
		int getStartIndex() const;
	protected:
		virtual void writeFile(LPCWSTR filename, void* buffer, DWORD dwBytesToWrite, int imgIdx) = 0;

	protected:
		static const uint NumStreams = 2;
		rg::MemoryManager* mgr;
		rg::StreamPtr m_streams[NumStreams];
		void* m_buffer[NumStreams];
		rg::Image<T, 3>* m_img;
		int m_startIndex;
	public:
		RgSignal<void(const float&)> progress_event;
	};


	template <typename T>
	class RIGELCORE_API ImageFileRawSequenceWriter : public ImageFileSequenceWriter<T>
	{
	public:
		ImageFileRawSequenceWriter();
		virtual ~ImageFileRawSequenceWriter();

	protected:
		void writeFile(LPCWSTR filename, void* buffer, DWORD dwBytesToWrite, int imgIdx) override;
		HANDLE m_hFile;
	};	



	template <typename T>
	class RIGELCORE_API ImageFileTiffSequenceWriter : public ImageFileSequenceWriter<T>
	{
	public:
		ImageFileTiffSequenceWriter() {}
		virtual ~ImageFileTiffSequenceWriter() {}

	private:
		void writeFile(LPCWSTR filename, void* buffer, DWORD dwBytesToWrite, int imgIdx) override;
	};


	template <typename T>
	class RIGELCORE_API ImageFileDicomSequenceWriter : public ImageFileSequenceWriter<T>
	{
	public:
		ImageFileDicomSequenceWriter();
		virtual ~ImageFileDicomSequenceWriter();

	public:
		void setPatientID(const String& val);
		void setPatientName(const String& val);

	public:
		void setStudyInstanceUID(const String& val);
		void setStudyID(const String& val);
		void setStudyDescription(const String& val);
		void setStudyTime(const Time& val);

	public:
		void setSeriesInstanceUID(const String& val);
		void setSeriesNum(const String& val);
		void setSeriesDescription(const String& val);
		void setSeriesTime(const Time& val);
		void setModality(rg::String val);

	public:
		void setTag(const DicomTag& tag, const String& val);
		void setTag(const DicomTag& tag, float val);
		void setTag(const DicomTag& tag, int val);

	private:
		void writeFile(LPCWSTR filename, void* buffer, DWORD dwBytesToWrite, int imgIdx) override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};

	

}