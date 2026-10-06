#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgImage.h"

namespace rg
{
	rgPointerDeclaration(PipelineImage2DDataObject);
	rgPointerDeclaration(PipelineImage3DDataObject);

	/**
	 * @brief 2D 영상 시퀀스가 담고 있는 물리 도메인을 나타낸다.
	 * @ingroup Pipeline
	 */
	enum class PipelineImageSequenceDomain
	{
		Unknown, ///< 도메인을 알 수 없다.
		Raw, ///< 검출기 원본 계측값이다.
		Transmittance, ///< 투과율 도메인이다.
		Attenuation ///< 감쇠(선적분) 도메인이다.
	};

	/**
	 * @brief 2D 영상 시퀀스의 도메인과 양자화 스케일을 나타내는 런타임 메타데이터이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineImageSequenceDomainInfo
	{
		PipelineImageSequenceDomain Domain = PipelineImageSequenceDomain::Unknown; ///< 시퀀스 도메인.
		double QuantizationScale = 1.0; ///< 정수 픽셀값을 실수 물리량으로 되돌릴 때 사용할 스케일.
	};

	/**
	 * @brief 영상 intensity 범위에 대한 메타데이터이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineImageIntensityMetadata
	{
		bool RangeKnown = false; ///< Min/Max 값이 유효하면 true이다.
		float Min = 0.0f; ///< 알려진 intensity 최소값.
		float Max = 1.0f; ///< 알려진 intensity 최대값.
	};

	/**
	 * @brief 단일 2D BufferedImage와 intensity metadata를 파이프라인 데이터로 전달한다.
	 *
	 * PipelineImage2DDataObject는 2D 영상 Tool의 표준 입력/출력 payload이다. 영상 포인터와 함께
	 * intensity 범위 metadata를 보관하여 정규화 파라미터 해석, 표시 window 설정, 후속 Tool의
	 * metadata 보존 정책에 사용할 수 있게 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineImage2DDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineImage2DDataObject;
		using Pointer = PipelineImage2DDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineImage2DDataObject);

	public:
		/**
		 * @brief 2D 영상 데이터 객체를 소멸한다.
		 */
		~PipelineImage2DDataObject() override;

		/**
		 * @brief 보관 중인 2D 영상을 반환한다.
		 * @return 2D BufferedImage 포인터.
		 */
		BufferedImage2Ptr getImage() const;

		/**
		 * @brief 2D 영상을 설정한다.
		 * @param image 보관할 2D BufferedImage.
		 */
		void setImage(BufferedImage2Ptr image);

		/**
		 * @brief 현재 intensity metadata를 반환한다.
		 * @return intensity metadata.
		 */
		const PipelineImageIntensityMetadata& getIntensityMetadata() const;

		/**
		 * @brief intensity metadata를 설정한다.
		 * @param metadata 새 intensity metadata.
		 */
		void setIntensityMetadata(const PipelineImageIntensityMetadata& metadata);

		/**
		 * @brief intensity metadata를 기본값으로 초기화한다.
		 */
		void clearIntensityMetadata();

		/**
		 * @brief 현재 영상 픽셀에서 intensity metadata를 계산한다.
		 * @return 계산에 성공하면 true이고, 영상이 없거나 지원하지 않는 형식이면 false이다.
		 */
		bool computeIntensityMetadata();

		/**
		 * @brief 다른 2D 영상 데이터 객체의 intensity metadata를 복사한다.
		 * @param source metadata를 복사할 원본 데이터 객체. nullptr이면 metadata를 초기화한다.
		 */
		void copyIntensityMetadataFrom(PipelineImage2DDataObjectPtr source);

		/**
		 * @brief 보유 2D 영상의 dimension을 shape descriptor로 반환한다.
		 * @return Image2D kind에 z=1 크기. 영상이 없으면 Known=false이다.
		 */
		PipelineShapeDescriptor describeShape() const override;

	protected:
		PipelineImage2DDataObject();

	private:
		BufferedImage2Ptr m_image;
		PipelineImageIntensityMetadata m_intensityMetadata;
	};

	/**
	 * @brief 단일 3D BufferedImage와 intensity metadata를 파이프라인 데이터로 전달한다.
	 *
	 * PipelineImage3DDataObject는 볼륨 기반 Tool의 표준 입력/출력 payload이다. 3D 영상 포인터와
	 * intensity 범위 metadata를 함께 보관해 2D 영상 객체와 같은 방식으로 파라미터 정규화와
	 * 표시 정책에 활용할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineImage3DDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineImage3DDataObject;
		using Pointer = PipelineImage3DDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineImage3DDataObject);

	public:
		/**
		 * @brief 3D 영상 데이터 객체를 소멸한다.
		 */
		~PipelineImage3DDataObject() override;

		/**
		 * @brief 보관 중인 3D 영상을 반환한다.
		 * @return 3D BufferedImage 포인터.
		 */
		BufferedImage3Ptr getImage() const;

		/**
		 * @brief 3D 영상을 설정한다.
		 * @param image 보관할 3D BufferedImage.
		 */
		void setImage(BufferedImage3Ptr image);

		/**
		 * @brief 현재 intensity metadata를 반환한다.
		 * @return intensity metadata.
		 */
		const PipelineImageIntensityMetadata& getIntensityMetadata() const;

		/**
		 * @brief intensity metadata를 설정한다.
		 * @param metadata 새 intensity metadata.
		 */
		void setIntensityMetadata(const PipelineImageIntensityMetadata& metadata);

		/**
		 * @brief intensity metadata를 기본값으로 초기화한다.
		 */
		void clearIntensityMetadata();

		/**
		 * @brief 현재 3D 영상 픽셀에서 intensity metadata를 계산한다.
		 * @return 계산에 성공하면 true이고, 영상이 없거나 지원하지 않는 형식이면 false이다.
		 */
		bool computeIntensityMetadata();

		/**
		 * @brief 다른 3D 영상 데이터 객체의 intensity metadata를 복사한다.
		 * @param source metadata를 복사할 원본 데이터 객체. nullptr이면 metadata를 초기화한다.
		 */
		void copyIntensityMetadataFrom(PipelineImage3DDataObjectPtr source);

		/**
		 * @brief 보유 3D 볼륨의 dimension을 shape descriptor로 반환한다.
		 * @return Image3D kind에 z=depth 크기. 영상이 없으면 Known=false이다.
		 */
		PipelineShapeDescriptor describeShape() const override;

	protected:
		PipelineImage3DDataObject();

	private:
		BufferedImage3Ptr m_image;
		PipelineImageIntensityMetadata m_intensityMetadata;
	};
}
