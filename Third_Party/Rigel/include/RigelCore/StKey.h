#pragma once
#include "RgStringTable.h"





namespace rg
{
	struct StKey
	{
		StKey();
		String CollIdxOutOfRange;				////"idx of collection is out of range";
		String CollItemAlreadyExists;           ////"The item already exists";
		String CollItemNotExists;				////"The item does not exists";
		String LicenseFeatureError;				////"You do not have permission for the requested action. Please check the license.";
		String NotInitYet;						////"Not Initialized Yet, %s";
		String AlreadyInit;						////"Already Initialized , %s";
		String FloatRangeError;					////"Value (%.f) is out of range. The value must be in [%.f ~ %.f]";
		String IntRangeError;					////"Value (%u) is out of range. The value must be in [%d ~ %d]";
		String UIntRangeError;					////"Value (%u) is out of range. The value must be in [%u ~ %u]";
		String FloatInvalidRange;				////"Given range is invalid.[%.f~%.f]";
		String UIntInvalidRange;				////"Given range is invalid.[%u~%u]";
		String EnumInvalidValue;				////"Given value is invalid.";
		String InvalidTypeCasting;				////"Invalid type casting.";
		String OutOfMemory;						////"Out Of Memory.";
		String DeviceIDError;					////"Invalid GPU Device ID : %d / Available number of GPUs. : %d";
		String ArchiveReadClassTagFailed;       ////"Invalid runtime class tag";
		String ArchiveReadSchemaFailed;         ////"Invalid runtime class schema";
		String ArchiveReadClassNameFailed;      ////"Invalid runtime class name";
		String FileUnsupportedFmt;				////"File (%s) isn't supported.";
		String FileOpenError;					////"File (%s) Open is failed";
		String FileReadOpenFail;				////"cannot open file in read mode (%s)";
		String FileWriteOpenFail;				////"cannot open file in write mode (%s)";
		String FileSizeError;					////"Requested operation could not be performed due to a file size problem\r\nFilename : %s\r\n(File Size : %lld / Requested File Size : %lld)";
		String FileNotFoundError;				////"File (%s) not found";
		String FileIOError;						////"File I/O Error (%s : %s)";
		String FilenameEmptyError;				////"filename cannot be empty";
		String DirCreateUncError;				////"The path name cannot be a UNC name";
		String DirCreateError;					////"Directory creation Error (%s)";
		String DirDeleteNonExistingError;       ////"The directory to delete doesn't exist";
		String DirNotExist;						////"The directory(%s) doesn't exist";
		String ArrayMapKeyNotExist;             ////"Requested key doesn't exist";
		String ArrayMapKeyAlreadyExist;         ////"Requested key already exist";
		String FontNotExists;					////"The requested font type face (%s) does not exists";
		String RegFunctionError;				////"%s failed. Error(%d) : %s";
		String RegEnumSubKeyError;				////"Cannot enumerate subkeys: RegEnumKeyEx failed. Error(%d) : %s";
		String RegEnumValueError;				////"Cannot enumerate values: RegEnumValue failed. Error(%d) : %s";
		String RegQueryValueError;				////"Cannot get the value type: RegQueryValueEx failed. Error(%d) : %s";
		String RegSetBinaryError;				////"Cannot write binary data value: RegSetValueEx failed. Error(%d) : %s";
		String RegSetDwordError;				////"Cannot write DWORD data value: RegSetValueEx failed. Error(%d) : %s";
		String RegSetQwordError;				////"Cannot write QWORD data value: RegSetValueEx failed. Error(%d) : %s";
		String RegSetStringError;				////"Cannot write string data value: RegSetValueEx failed. Error(%d) : %s";
		String RegSetMulStrError;				////"Cannot write multi-string value: RegSetValueEx failed. Error(%d) : %s";
		String RegGetBinaryError;				////"Cannot get binary value: RegGetValue failed. Error(%d) : %s";
		String RegGetDwordError;				////"Cannot get DWORD value: RegGetValue failed. Error(%d) : %s";
		String RegGetQwordError;				////"Cannot get QWORD value: RegGetValue failed. Error(%d) : %s";
		String RegGetStringError;				////"Cannot get string value: RegGetValue failed. Error(%d) : %s";
		String RegGetStrSzError;				////"Cannot get size of string value: RegGetValue failed. Error(%d) : %s";
		String RegGetExpStrError;				////"Cannot get expand string value: RegGetValue failed. Error(%d) : %s";
		String RegGetExpStrSzError;             ////"Cannot get size of expand string value: RegGetValue failed.. Error(%d) : %s";
		String RegGetMulStrError;				////"Cannot get multi-string value: RegGetValue failed. Error(%d) : %s";
		String RegGetMulStrSzError;             ////"Cannot get size of multi-string value: RegGetValue failed.. Error(%d) : %s";
		String NegImgSizeError;					////"Negative or zero size is not allowed.";
		String OutOfImgRegion;					////"Image Region is out of original region , ";
		String ImgNotAllocYet;					////"Image object must be allocated first";
		String Img_CopyOf_SizeError;             ////"Right hand side image of CopyOf operation must have the same size with the source image";
		String Img_SetNegSpacingError;           ////"Negative spacing is not supported and may result in undefined behavior. Spacing is %s";
		String ImgLoad_NotRGB;					////"You've requested to load RGB, but image format is not RGB";
		String ImgLoad_NotGray;					////"Number of channel must be 1";
		String ImgRegionOutOfRegion;             ////"Requested region is out of parent region";
		String ImgSizeDiff;						////"Not allowed array size";
		String ImgUnsupportedFormat;             ////"Unsupported Image Format";
		String MatrixDetZero;					////"Determinant of the matrix is zero, singular matrix";
		String MemcpyFailed;						////"Memory copy failed for the following reason, %s";
		String MemallocFailed;					////"Memory (Size : %zu) allocation failed for the following reason, %s";
		String GpuMemallocFailed1D;              ////"GPU Memory (Size:%zu, Device:%d) allocation failed for the following reason, %s";
		String GpuMemallocFailed2D;              ////"GPU Memory (Size:%dx%d, Device:%d) allocation failed for the following reason, %s";
		String GpuMemallocFailed3D;              ////"GPU Memory (Size:%dx%dx%d, Device:%d) allocation failed for the following reason, %s";
		String TextureAllocFailed;				////"Texture mapping failed for the following reason, %s";
		String ImgProcDiffMemType;				////"Image Processing Operation : Different Device Memory Type";
		String ImgProcDiffSize;					////"Image Processing Operation : Different Image Size";
		String ImgProcNotExpectedImgSize;        ////"Not expected image size : Expected : %dx%d / Actual : %dx%d"; // "두 이미지의 크기가 다른 경우";
		String ImgProcDiffDevID;					////"Image Processing Operation : Different Device ID"; // "두 이미지가 다른 장치에 할당되어 있는 경우";
		String ImgProcResizeRange1;              ////"Image Resize Range must be in 0 ~ 1000, your request : %.2f"; // "Resize 연산에서 잘못된 Scale Factor 가 주어진 경우";
		String ImgProcResizeRange2;              ////"Image Resize Range must be in 0 ~ 1000, your request : %.2f, %.2f"; // "Resize 연산에서 잘못된 Scale Factor 가 주어진 경우";
		String ImgProcResizeRange3;              ////"Image Resize Range must be in 0 ~ 1000, your request : %.2f, %.2f, %.2f"; // "Resize 연산에서 잘못된 Scale Factor 가 주어진 경우";
		String TooLargeConvKernel;				////"Requested Convolution Kernel Size (%s) is greater than the maximum kernel size(%d)"; // "Convolution Kernel 의 크기가 한계치보다 큰 경우";
		String ImgProcNotInplaceFilter;          ////"Requested filter doesn't support inplace opeation. Input and output buffer must be point to different object."; // "Inplace 연산자가 아닌데, 입력과 출력을 같은 버퍼를 넣은 경우";
		String ImgProcConvolve;					////"Image Convolution Error, %s"; // "Convolution 연산 도중 CUDA Kernel 예외 발생";
		String ImgProcConvZeroKernelSize;        ////"Convolution Kernel size must be greater than 1, %s"; // "Convolution 연산 도중 CUDA Kernel 예외 발생";
		String ImgProcMedianEvenKnlSize;         ////"Median Kernel Size must be odd"; // "Median Filter 의 크기가 짝수로 입력된 경우";
		String ImgProcMedianSmallKnlSize;        ////"Median Kernel Size must be greater than 3 for all dimensions"; // "Median Filter 의 크기가 짝수로 입력된 경우";
		String ImgProcMedianLargeKnlSize3D;      ////"3D Median kernel size must be 13 or smaller for each dimension"; // "3D Median 커널이 GPU 공유메모리 한도를 넘는 경우";
		String ImgProcNotExpectedSize;           ////"Image Size is different from the expected size (Expected : %s / Actual : %s)"; // "이미지의 크기가 기대된 크기와 다른 경우";
		String VizSpaceNotExist;					////"Given space name (%s) does not exist."; // "";
		String VizDeleteRootSpace;				////"You cannot remove the root space."; // "";
		String VizBrushLayer0;					////"Brush layer cannot be layer 0"; // "";
		String VizEmptyLayerName;				////"Empty layer name is not allowed"; // "";
		String VizExistingLayerName;             ////"The layer name already exists"; // "";
		String VizFontOpenFailed;                ////"Could not open font %s"; // "";
		String RadDcmFailToRead;                 ////"Invalid DICOM file %s"; // "";
		String RadDcmNotLoaded;					////"DICOM information is not loaded"; // "";
		String RadDcmSizeError;					////"Unmatched Image Size(buffer size : %dx%d / file size : %dx%d)"; // "";
		String RadDcmFormatError;				////"Unmatched Image Format (image object format: %d / file format: %d)"; // "";
		String DcmImageCountError;				////"The number of Dicom images error (number of filenames: %d / number of images: %d)"; // "";
	};





}