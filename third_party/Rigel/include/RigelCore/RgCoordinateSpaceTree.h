#ifndef _RIGELCORE_COORDINATE_SPACE_TREE__
#define _RIGELCORE_COORDINATE_SPACE_TREE__
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgCoordinateSpaceDefs.h"





namespace rg
{
		template <uint Dim>
		class RIGELCORE_API CoordinateSpaceTree : public Object
		{
		public:
			rgClassNameMacro(CoordinateSpaceTree);

			using TransformMatrix = Matrix<float, Dim + 1, Dim + 1>;

		public:
			CoordinateSpaceTree();

			CoordinateSpaceTree(const CoordinateSpaceTree& rhs);

			virtual ~CoordinateSpaceTree();

		public:
			CoordinateSpaceTree& operator=(const CoordinateSpaceTree& rhs);

			bool operator==(const CoordinateSpaceTree& rhs) const;

			bool operator!=(const CoordinateSpaceTree& rhs) const;

			bool equals(const CoordinateSpaceTree* rhs) const;

		public:
			__declspec(property(get = getRootName)) String RootName;
			const String& getRootName() const;

			__declspec(property(get = numberOfSpaceNames)) size_t	NumberOfSpaceNames;
			size_t numberOfSpaceNames() const;

		public:
			void addSpace(const String& parentSpaceName, const String& newSpaceName, const TransformMatrix& transformMatrix);

			void removeSpace(const String& spaceName);

			bool exist(const String& spaceName) const;

			Collection<String> getChildNames(const String& spaceName) const;

			const String& getParentName(const String& spaceName) const;

			Collection<String> getTransformPath(const String& fromSpaceName, const String& toSpaceName) const;

			TransformMatrix getTransform(const String& fromSpaceName, const String& toSpaceName) const;


		public:
			void copyOf(const CoordinateSpaceTree& rhs);

		public:
			void setTransformMatrix(const String& fromSpaceName, const String& toSpaceName, const TransformMatrix& transformMatrix);

			const TransformMatrix& getTransformMatrix(const String& fromSpaceName, const String& toSpaceName) const;

			TransformMatrix& getTransformMatrix(const String& fromSpaceName, const String& toSpaceName);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

			void printSelf(std::wostream& os, Indent indent) const override;
		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
	};
}



rgRegisterSerializableClass(rg::CoordinateSpaceTree<2>, rg::Object, 0);
rgRegisterSerializableClass(rg::CoordinateSpaceTree<3>, rg::Object, 0);


#endif
