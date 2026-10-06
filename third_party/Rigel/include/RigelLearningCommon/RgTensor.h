#pragma once
#include "RgLearningDef.h"
#include "RgManagedBuffer.h"
#include "RigelCore/RgCollection.hpp"

namespace rg
{
	using TensorShapeType = std::vector<int64>;

	rgPointerDeclaration(Tensor);
	class RIGELLEARNINGCOMMON_API Tensor : public rg::Object
	{
	public:
		using Self = Tensor;
		using Pointer = std::shared_ptr<Self>;
		using Collection = rg::Collection<Pointer>;
		rgClassNameMacro(Tensor);
		rgNewVariadicMacro(Self);

	public:
		Tensor(rg::TensorDataType type, RgMemType memtype, uint devid = 0);

		// 1D Tensor
		Tensor(const RgSize1u& size, rg::ImageFormat format, RgMemType memtype, uint devid = 0);
		Tensor(const RgSize1u& size, rg::TensorDataType type, RgMemType memtype, uint devid = 0);
		Tensor(const rg::BufferedImage<1>* image);

		// 2D Tensor
		Tensor(const RgSize2u& size, rg::ImageFormat format, RgMemType memtype, uint devid = 0);
		Tensor(const RgSize2u& size, rg::TensorDataType type, RgMemType memtype, uint devid = 0);
		Tensor(const rg::BufferedImage<2>* image);

		// 3D Tensor
		Tensor(const RgSize3u& size, rg::ImageFormat format, RgMemType memtype, uint devid = 0);
		Tensor(const RgSize3u& size, rg::TensorDataType type, RgMemType memtype, uint devid = 0);
		Tensor(const rg::BufferedImage<3>* image);
		
		// 4D Tensor
		Tensor(const rg::Size<uint, 4>& size, rg::ImageFormat format, RgMemType memtype, uint devid = 0);
		Tensor(const rg::Size<uint, 4>& size, rg::TensorDataType type, RgMemType memtype, uint devid = 0);

		// Stacked Tensor (new axis 0)
		Tensor(const rg::Tensor::Collection& tensors);

		// Tensor with data pointer		
		Tensor(rg::TensorDataType type, const rg::TensorShapeType& shape, RgMemType memtype, const void* refptr, uint devid = 0);

		virtual ~Tensor(void);
	
	public:
		__declspec(property(get = getNumDimensions)) size_t Dimensions;
		size_t getNumDimensions() const { return m_shape.size(); }

		__declspec(property(get = getDataType)) rg::TensorDataType DataType;
		rg::TensorDataType getDataType() const { return m_data_type; }

		__declspec(property(get = getShape)) const rg::TensorShapeType& Shape;
		const rg::TensorShapeType& getShape() const { return m_shape; }
		void getShapeVector(rg::TensorShapeType& shape) const;

		__declspec(property(get = getMemType)) RgMemType MemType;
		RgMemType getMemType() const { return m_mem_type; }

		__declspec(property(get = getDeviceID)) uint DeviceID;
		uint getDeviceID() const { return m_dev_id; }

		__declspec(property(get = getNumElements)) size_t Elements;
		size_t getNumElements() const;

		__declspec(property(get = getBytes)) size_t Bytes;
		size_t getBytes() const;

		__declspec(property(get = isSymbolicShape)) bool SymbolicShape;
		bool isSymbolicShape() const;

	public:
		void create(const rg::TensorShapeType& shape, const void* refptr = nullptr);

		template <uint Dim>
		void upload(const rg::BufferedImage<Dim>* image, rg::Stream* s = nullptr);
		void upload(const void* ptr, rg::Stream* s = nullptr);
		void download(void* ptr, rg::Stream* s = nullptr) const;
		
		rg::ManagedBufferPtr getBuffer() const;
		rg::ManagedBufferPtr getBuffer(RgMemType memtype, uint devid = 0) const;
		rg::TensorPtr getTensor(uint idx) const;
		rg::BufferedImage2Ptr getTensorAsImage2D() const;
		rg::BufferedImage3Ptr getTensorAsImage3D() const;

	protected:
		const rg::TensorDataType m_data_type = rg::TensorDataType::Undefined;
		const RgMemType m_mem_type;
		const uint m_dev_id;
		rg::TensorShapeType m_shape;
		mutable rg::ManagedBufferPtr m_mng_buffer;
		rg::TensorConstPtr m_ref_mng_tensor;
	};
}
