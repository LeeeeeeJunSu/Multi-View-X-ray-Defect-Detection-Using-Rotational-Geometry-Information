#pragma once


namespace rg
{
	/// @ingroup CoreEnum
	/// @brief Enumeration for DICOM Value Representation
	enum class DicomVR
	{
		AE,	///< application entity title		
		AS,	///< age string		
		AT,	///< attribute tag		
		CS,	///< code string		
		DA,	///< date string		
		DS,	///< decimal string		
		DT,	///< date time string		
		FL,	///< float single-precision		
		FD,	///< float double-precision		
		IS,	///< integer string		
		LO,	///< long string		
		LT,	///< long text		
		OB,	///< other byte		
		OF,	///< other float		
		OW,	///< other word		
		PN,	///< person name		
		SH,	///< short string		
		SL,	///< signed long		
		SQ,	///< sequence of items		
		SS,	///< signed short		
		ST,	///< short text		
		TM,	///< time string		
		UI,	///< unique identifier		
		UL,	///< unsigned long		
		US,	///< unsigned short		
		UT,	///< unlimited text
		ox,	///< OB or OW depending on context
		xs,	///< SS or US depending on context
		lt,	///< US, SS or OW depending on context, used for LUT Data (thus the name)
		na,	///< na="not applicable", for data which has no VR
		up,	///< up="unsigned pointer", used internally for DICOMDIR support
		item,	///< used internally for items
		metainfo,	///< used internally for meta info datasets
		dataset,	///< used internally for datasets
		fileFormat,	///< used internally for DICOM files
		dicomDir,	///< used internally for DICOMDIR objects
		dirRecord,	///< used internally for DICOMDIR records
		pixelSQ,	///< used internally for pixel sequences in a compressed image
		pixelItem,	///< used internally for pixel items in a compressed image
		UNKNOWN,	///< used internally for elements with unknown VR (encoded with 4-byte length field in explicit VR)
		UN,	///< unknown value representation
		PixelData,	///< used internally for uncompressed pixeld data
		OverlayData,	///< used internally for overlay data
		UNKNOWN2B	///< used internally for elements with unknown VR with 2-byte length field in explicit VR
	};
}
