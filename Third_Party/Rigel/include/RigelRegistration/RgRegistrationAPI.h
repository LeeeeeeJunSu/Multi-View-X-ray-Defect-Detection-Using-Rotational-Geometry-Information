#pragma once
#include "RgRegistrationExport.h"
#include "RigelCore/RgBasicDefs.h"
#include <memory>
#include <vector>

namespace rg
{
	class String;
	template <uint, uint> class TransformBase;
	template <uint I, uint O>
	using TransformBasePtr = std::shared_ptr<TransformBase<I, O>>;
}

template <uint I, uint O>
RIGELREGISTRATION_API void rgSerializeTransform(const rg::String& filename, rg::TransformBasePtr<I, O> transform);

template <uint I, uint O>
RIGELREGISTRATION_API void rgSerializeTransforms(const rg::String& filename, const std::vector<rg::TransformBasePtr<I, O>>& transforms);

template <uint I, uint O>
RIGELREGISTRATION_API void rgDeserializeTransform(const rg::String& filename, rg::TransformBasePtr<I, O>& transform);

template <uint I, uint O>
RIGELREGISTRATION_API rg::TransformBasePtr<I, O> rgDeserializeTransform(const rg::String& filename);

template <uint I, uint O>
RIGELREGISTRATION_API void rgDeserializeTransforms(const rg::String& filename, std::vector<rg::TransformBasePtr<I, O>>& transforms);

template <uint I, uint O>
RIGELREGISTRATION_API std::vector<rg::TransformBasePtr<I, O>> rgDeserializeTransforms(const rg::String& filename);
