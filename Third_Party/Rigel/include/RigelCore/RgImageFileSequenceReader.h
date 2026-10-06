#pragma once
#include "RigelCore/RgStream.h"
#include "RigelCore/RgMemoryManager.h"
#include "RigelCore/RgDicomTag.h"
#include "RgTime.h"
#include "RigelCore/RgThread.hpp"
#include "RigelCore/RgSignal.hpp"







namespace rg
{
	template <typename T>
	class RIGELCORE_API ImageFileSequenceReader
	{
	public:
		ImageFileSequenceReader();
		virtual ~ImageFileSequenceReader();

	public:
		typename rg::Image<T, 3>::Pointer read(rg::String& nameTemplint, int numOfFiles, RgMemType memType, int devID, Win32Event& stopEvent);
		void read(rg::String& nameTempl, rg::Image<T, 3>* img, rg::Win32Event& stopEvent);

		typename rg::Image<T, 3>::Pointer fileWaitRead(rg::String& nameTempl, int numOfFiles, RgMemType memType, int devID, Win32Event& stopEvent);
		void fileWaitRead(rg::String& nameTempl, rg::Image<T, 3>* img, rg::Win32Event& stopEvent);



		void setStartIndex(const int& val);
		int getStartIndex() const;

		void setHeaderSize(const int& val);
		int getHeaderSize() const;

		void setSampling(const int& val);
		int getSampling() const;

		void setWaitingTimeout(const int& val);
		int getWaitingTimeout() const;


	public:
		RgSignal<void(const float&)> progress_event;

	protected:
		virtual typename rg::Image<T, 3>::Pointer createImage(rg::String& nameTempl, int numOfFiles, RgMemType memType, int devID) = 0;
		virtual void readFile(LPCWSTR filename, void* buffer, DWORD dwBytesToRead) = 0;

	protected:
		static const uint NumStreams = 2;
		rg::MemoryManager* mgr;
		rg::StreamPtr m_streams[NumStreams];
		void* m_buffer[NumStreams];
		rg::Image<T, 3>* m_img;
		int m_startIndex;
		int m_headerSize;
		int m_sampling;
		int m_waitingTimeout;
	};



	template <typename T>
	class RIGELCORE_API ImageFileRawSequenceReader : public ImageFileSequenceReader<T>
	{
	public:
		ImageFileRawSequenceReader();
		virtual ~ImageFileRawSequenceReader();

	protected:
		typename rg::Image<T, 3>::Pointer createImage(rg::String& nameTempl, int numOfFiles, RgMemType memType, int devID) override;
		void readFile(LPCWSTR filename, void* buffer, DWORD dwBytesToRead) override;
		HANDLE m_hFile;
	};


	template <typename T>
	class RIGELCORE_API ImageFileTiffSequenceReader : public ImageFileSequenceReader<T>
	{
	public:
		ImageFileTiffSequenceReader() {}
		virtual ~ImageFileTiffSequenceReader() {}

	private:
		typename rg::Image<T, 3>::Pointer createImage(rg::String& nameTempl, int numOfFiles, RgMemType memType, int devID) override;
		void readFile(LPCWSTR filename, void* buffer, DWORD dwBytesToRead) override;
	};


	template <typename T>
	class RIGELCORE_API ImageFileDicomSequenceReader : public ImageFileSequenceReader<T>
	{
	public:
		ImageFileDicomSequenceReader();
		virtual ~ImageFileDicomSequenceReader();

	public:
		const String& getPatientID() const;
		const String& getPatientName() const;
		const String& getStudyInstanceUID() const;
		const String& getStudyID() const;
		const String& getStudyDescription() const;
		const rg::Time& getStudyTime() const;
		const String& getSeriesInstanceUID() const;
		const String& getSeriesNum() const;
		const String& getSeriesDescription() const;
		const Time& getSeriesTime() const;
		const String& getModality() const;

	private:
		typename rg::Image<T, 3>::Pointer createImage(rg::String& nameTempl, int numOfFiles, RgMemType memType, int devID) override;
		void readFile(LPCWSTR filename, void* buffer, DWORD dwBytesToRead) override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}