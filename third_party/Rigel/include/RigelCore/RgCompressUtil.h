#pragma once
#include "RgSignal.hpp"

namespace rg
{
	/// --------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A CompressUtil api.
	class RIGELCORE_API CompressUtil
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Compresses the given source directory into a zip file.
		/// 
		/// @param	src_dir		   	Source directory to compress.
		/// @param	zip_file_path	Path to the output zip file.
		/// @param	password	   	(Optional) Password for the zip file.
		/// @param	progress_evt   	(Optional) Progress event signal.
		
		static void compress(
			const rg::String& src_dir,
			const rg::String& zip_file_path,
			const rg::String& password = L"",
			RgSignal<void(const float&)>* progress_evt = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Compresses the given list of files into a zip file.
		/// 
		/// @param	file_path_list	List of file paths to compress.
		/// @param	zip_file_path	Path to the output zip file.
		/// @param	base_dir	   	(Optional) Base directory to determine relative paths in the zip.
		///							If empty, files are compressed without directory structure.
		/// @param	password	   	(Optional) Password for the zip file.
		/// @param	progress_evt   	(Optional) Progress event signal.

		static void compress(
			const std::vector<rg::String>& file_path_list,
			const rg::String& zip_file_path,
			const rg::String& base_dir = L"",
			const rg::String& password = L"",
			RgSignal<void(const float&)>* progress_evt = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Decompresses the given zip file into the destination directory.
		/// 
		/// @param	zip_file_path	Path to the zip file to decompress.
		/// @param	dst_dir		   	Destination directory for the decompressed files.
		/// @param	password	   	(Optional) Password for the zip file.
		/// @param	progress_evt   	(Optional) Progress event signal.

		static void decompress(
			const rg::String& zip_file_path,
			const rg::String& dst_dir,
			const rg::String& password = L"",
			RgSignal<void(const float&)>* progress_evt = nullptr);
	};
}

