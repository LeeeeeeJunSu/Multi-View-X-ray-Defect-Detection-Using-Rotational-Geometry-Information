#pragma once
#include "RgPipelineDataObject.h"

namespace rg
{
	struct RIGELPIPELINE_API PipelineFeatureColumnDescriptor
	{
		String Id;
		String DisplayName;
		String Group;
		String Unit;
	};

	struct RIGELPIPELINE_API PipelineFeatureRowDescriptor
	{
		uint64_t Key = 0;
		String Name;
	};

	struct RIGELPIPELINE_API PipelineFeatureExtractionMetadata
	{
		String Key;
		String Value;
	};

	rgPointerDeclaration(PipelineFeatureMatrixDataObject);

	class RIGELPIPELINE_API PipelineFeatureMatrixDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineFeatureMatrixDataObject;
		using Pointer = PipelineFeatureMatrixDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineFeatureMatrixDataObject);

	public:
		static const String& DataType();
		~PipelineFeatureMatrixDataObject() override;

		const String& getSchemaId() const;
		void setSchemaId(const String& schemaId);

		const std::vector<PipelineFeatureExtractionMetadata>& getExtractionMetadata() const;
		void setExtractionMetadata(const std::vector<PipelineFeatureExtractionMetadata>& metadata);

		const std::vector<PipelineFeatureColumnDescriptor>& getColumns() const;
		const std::vector<PipelineFeatureRowDescriptor>& getRows() const;
		const std::vector<float>& getValues() const;
		size_t getColumnCount() const;
		size_t getRowCount() const;
		float getValue(size_t row, size_t column) const;

		void setMatrix(const std::vector<PipelineFeatureColumnDescriptor>& columns,
			const std::vector<PipelineFeatureRowDescriptor>& rows,
			const std::vector<float>& values);

	protected:
		PipelineFeatureMatrixDataObject();

	private:
		String m_schemaId;
		std::vector<PipelineFeatureExtractionMetadata> m_extractionMetadata;
		std::vector<PipelineFeatureColumnDescriptor> m_columns;
		std::vector<PipelineFeatureRowDescriptor> m_rows;
		std::vector<float> m_values;
	};
}
