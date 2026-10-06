#ifndef __RG_SERIALIZATION_H__
#define __RG_SERIALIZATION_H__

// cereal 의 StaticObject<T> 는 모듈(DLL)마다 별도의 싱글턴 인스턴스를 만든다.
// polymorphic 직렬화 등록(binding map)과 실제 (역)직렬화가 서로 다른 DLL 에서 일어나면
// 등록 정보가 공유되지 않아 "unregistered polymorphic type" 예외가 발생한다.
// RigelCore 에서 명시적으로 인스턴스화하여 dllexport/dllimport 로 모든 모듈이
// 동일한 싱글턴을 공유하도록 한다. JSON 뿐 아니라 XML 아카이브와 PolymorphicCasters 도 포함해야
// 한다(예: RigelImageProcessing 의 Tool 을 RigelPipeline 의 PipelineJob::save/load 로 XML 저장/로드).
//
// 이력:
// - 커밋 66ed93dc3 (ref #1682): DLL별 StaticObject 분리 문제를 처음 수정. 당시에는
//   VS2015(v140, _MSC_VER <= 1900) + JSON 아카이브 한정으로 공유를 적용했다.
// - #387: v142(XML 아카이브) 빌드에서 동일 문제로 PipelineJob::save 가 실패해 확장.
//   DLL별 StaticObject 분리는 MSVC 전 버전에서 동일하게 발생하므로 _MSC_VER 게이트를
//   제거하고, XML/Binary 바인딩 맵과 PolymorphicCasters 까지 공유 대상에 포함했다.
//
// PolymorphicCasters/Versions 는 cereal 본체 include 이전에 dllimport 인스턴스화가 필요하다
// (nvcc EDG 제약). 소비자용 조기 선언은 RgCerealStaticObjectImport.h 로 분리했고, cereal 을
// 직접 include 하는 배포 헤더는 cereal include 앞에 그 헤더를 include 해야 한다(상세 주석 참조).
// 아카이브별 binding map 은 include 시점에 암시적 인스턴스화가 일어나지 않아 아래 블록으로 충분하다.
#include "RgCerealStaticObjectImport.h"

#include "cereal/archives/binary.hpp"
#include "cereal/archives/json.hpp"
#include "cereal/archives/xml.hpp"
#include "cereal/types/polymorphic.hpp"
#include "cereal/access.hpp"



#if defined(_MSC_VER)
namespace cereal {
	namespace detail {
		template class RIGELCORE_API ::cereal::detail::StaticObject<InputBindingMap<JSONInputArchive>>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<OutputBindingMap<JSONOutputArchive>>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<InputBindingMap<XMLInputArchive>>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<OutputBindingMap<XMLOutputArchive>>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<InputBindingMap<BinaryInputArchive>>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<OutputBindingMap<BinaryOutputArchive>>;
#	if defined(RIGELCORE_EXPORTS)
		// dllexport 는 멤버를 실제 인스턴스화하므로 완전한 타입이 필요해 여기서 수행한다.
		// (소비자 dllimport 는 RgCerealStaticObjectImport.h 에서 이미 선언됨 — 중복 선언 금지.)
		template class RIGELCORE_API ::cereal::detail::StaticObject<PolymorphicCasters>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<Versions>;
#	endif
	}
}
#endif







// ---------------------------------------------------------------------
//						Constraint on Serialization
// ---------------------------------------------------------------------
//  1. Derived 클래스로 Serialization / Base 클래스로 Deserialization 불가
//		- 반드시 Serialization 에 사용했던 클래스 타입으로 Deserialization 진행
//	2. Object 로 Serialization 진행하고 Pointer 로 Deserialization 불가
//		- 마찬가지로 반드시 동일한 타입으로 Serialization / Deserialization 진행해야 함
//	3. Raw Pointer 에 대해 Serialization 불가능
//		- Smart Shared Pointer 에 대해서만 Serialization 가능

#define rgMakeNvp(T) ::cereal::make_nvp(#T, T)
#define rgMakeNvp2(name, T) ::cereal::make_nvp(name, T)

#define rgSerializeBaseObject(ar, keyname, base_class_name)				\
	ar & rgMakeNvp2(keyname, cereal::base_class<base_class_name>(this));



#if defined(_MSC_VER)
#	if _MSC_VER <= 1900						// Visual Studio 2015 (v140)
#define rgRegisterSerializableClass(class_name, base_class_name, version_num)		\
CEREAL_REGISTER_TYPE(class_name)													\
CEREAL_REGISTER_POLYMORPHIC_RELATION(base_class_name, class_name)
#	else    // Visual Studio 2019 이상
#define rgRegisterSerializableClass(class_name, base_class_name, version_num)		\
CEREAL_CLASS_VERSION(class_name, version_num)										\
CEREAL_REGISTER_TYPE(class_name)													\
CEREAL_REGISTER_POLYMORPHIC_RELATION(base_class_name, class_name)
#	endif
#endif



#define rgRegisterClassVersion(class_name, version_num)					\
	CEREAL_CLASS_VERSION(class_name, version_num)




#if defined(_MSC_VER)
#	if _MSC_VER <= 1900						// Visual Studio 2015 (v140)
#		define rgRegisterClassVersionCond(class_name, version_num)					\
			CEREAL_CLASS_VERSION(class_name, version_num)
#	else
#		define rgRegisterClassVersionCond(class_name, version_num)			
#	endif
#endif






//------------------------------------------------------------------------------------------
// DLL 로부터 외부로 노출되는 클래스가 아닌 경우의 명시적 인스턴스화
#define rgInstantiateXmlSerialationFunction(class_name, version_num)									\
	template void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateBinarySerialationFunction(class_name, version_num)									\
	template void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);		\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateJsonSerialationFunction(class_name, version_num)									\
	template void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::JSONOutputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateAllSerialationFunction(class_name, version_num)									\
	template void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);			\
	template void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);		\
	template void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;	\
	template void class_name##::load(cereal::JSONInputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);


//------------------------------------------------------------------------------------------
// DLL 로부터 외부로 노출되는 클래스의 명시적 인스턴스화
#define rgInstantiateAndExportXmlSerialationFunction(class_name, version_num)												\
	template __declspec(dllexport) void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateAndExportBinarySerialationFunction(class_name, version_num)												\
	template __declspec(dllexport) void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateAndExportJsonSerialationFunction(class_name, version_num)												\
	template __declspec(dllexport) void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::JSONOutputArchive & archive, const uint  version);		\
	rgRegisterClassVersionCond(class_name, version_num);

#define rgInstantiateAndExportAllSerialationFunction(class_name, version_num)													\
	template __declspec(dllexport) void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;		\
	template __declspec(dllexport) void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);				\
	template __declspec(dllexport) void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);			\
	template __declspec(dllexport) void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;		\
	template __declspec(dllexport) void class_name##::load(cereal::JSONInputArchive & archive, const uint  version);			\
	rgRegisterClassVersionCond(class_name, version_num);


#define rgInstantiateAndExportAllSerialationFunctionX(class_name, version_num)													\
	template __declspec(dllexport) void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;		\
	template __declspec(dllexport) void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);				\
	template __declspec(dllexport) void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);			\
	template __declspec(dllexport) void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;		\
	template __declspec(dllexport) void class_name##::load(cereal::JSONInputArchive & archive, const uint  version);			\
	//rgRegisterClassVersionCond(class_name, version_num);




#define rgInstantiateAndExportAllSerialationFunction2(class_name, version_num)													\
	template __declspec(dllexport) void class_name##::save(cereal::XMLOutputArchive & archive, const uint  version) const;		\
	template __declspec(dllexport) void class_name##::load(cereal::XMLInputArchive & archive, const uint  version);				\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::XMLOutputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::XMLInputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	template __declspec(dllexport) void class_name##::save(cereal::BinaryOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::BinaryInputArchive & archive, const uint  version);			\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::BinaryOutputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::BinaryInputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	template __declspec(dllexport) void class_name##::save(cereal::JSONOutputArchive & archive, const uint  version) const;	\
	template __declspec(dllexport) void class_name##::load(cereal::JSONInputArchive & archive, const uint  version);			\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::JSONOutputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	template __declspec(dllexport) void class_name##::load_and_construct(cereal::JSONInputArchive & archive,  cereal::construct<class_name>& construct, const uint  version);				\
	rgRegisterClassVersionCond(class_name, version_num);



/// @ingroup CoreEnum
/// @brief ArchiveType for serialization
enum ArchiveType { 
	ArchiveXml,		///< Archive for XML serialization
	ArchiveBinary, 	///< Archive for binary serialization
	ArchiveJson, 	///< Archive for JSON serialization
	ArchiveAuto 	///< Automatically determine the archive type using file extension
};



RIGELCORE_API ArchiveType estimateArchiveType(const rg::String& filename);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Serialize the object
///
/// @tparam	SerializableObject	Type of the serializable object.
/// @param	filename	Filename of the file.
/// @param	obj			The object.
/// @param	arType  	(Optional) Type of the archive.

template <typename SerializableObject>
void rgSerialize(const rg::String& filename, const SerializableObject& obj, ArchiveType arType = ArchiveAuto)
{
	std::ofstream output(filename.convert(), std::ios::binary);
	output.imbue(std::locale::classic());
	if (arType == ArchiveAuto)
		arType = estimateArchiveType(filename);
	
	switch (arType)
	{
	case ArchiveXml:
	{
		cereal::XMLOutputArchive archive(output);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveJson:
	{
		cereal::JSONOutputArchive archive(output);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveBinary:
	{
		cereal::BinaryOutputArchive archive(output);
		archive(obj);
		break;
	}
	case ArchiveAuto:
		assert(0);
		break;
	}
	output.close();
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Deserializes from the given file
///
/// @tparam	SerializableObject	Type of the serializable object.
/// @param 		   	filename	Filename of the file.
/// @param        	obj			The object.
/// @param 		   	arType  	(Optional) Type of the archive.

template <typename SerializableObject>
void rgDeserialize(const rg::String& filename, SerializableObject& obj, ArchiveType arType = ArchiveAuto)
{
	std::ifstream input(filename.convert(), std::ios::binary);
	input.imbue(std::locale::classic());

	if (arType == ArchiveAuto)
		arType = estimateArchiveType(filename);
	
	switch (arType)
	{
	case ArchiveXml:
	{
		cereal::XMLInputArchive archive(input);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveJson:
	{
		cereal::JSONInputArchive archive(input);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveBinary:
	{
		cereal::BinaryInputArchive archive(input);
		archive(obj);
		break;
	}
	case ArchiveAuto:
		assert(0);
		break;
	}
	input.close();
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Deserializes the object from the given file
///
/// @tparam	SerializableObject	Type of the serializable object.
/// @param	filename	Filename of the file.
/// @param	arType  	(Optional) Type of the archive.
///
/// @return	A SerializableObject.

template <typename SerializableObject>
SerializableObject rgDeserialize(const rg::String& filename, ArchiveType arType = ArchiveAuto)
{
	SerializableObject obj;
	std::ifstream input(filename.convert(), std::ios::binary);
	input.imbue(std::locale::classic());
	if (arType == ArchiveAuto)
		arType = estimateArchiveType(filename);
	
	switch (arType)
	{
	case ArchiveXml:
	{
		cereal::XMLInputArchive archive(input);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveJson:
	{
		cereal::JSONInputArchive archive(input);
		archive(rgMakeNvp(obj));
		break;
	}
	case ArchiveBinary:
	{
		cereal::BinaryInputArchive archive(input);
		archive(obj);
		break;
	}
	case ArchiveAuto:
		break;
	}
	input.close();
	return obj;
}






#endif



