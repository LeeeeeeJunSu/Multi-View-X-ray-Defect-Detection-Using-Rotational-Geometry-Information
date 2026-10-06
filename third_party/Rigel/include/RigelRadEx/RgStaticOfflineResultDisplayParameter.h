#pragma once

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineResultDisplayParameter);
		class RIGELRADEX_API StaticOfflineResultDisplayParameter : public rg::Object
		{
		public:
			using Self = StaticOfflineResultDisplayParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(StaticOfflineResultDisplayParameter);
			rgNewMacro(Self);
			
		public:
			StaticOfflineResultDisplayParameter();
			StaticOfflineResultDisplayParameter(const Self& rhs);
			virtual ~StaticOfflineResultDisplayParameter();
			
			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			__declspec(property(get = getTrajectory, put = setTrajectory)) bool trajectory;
			bool getTrajectory() const;
			void setTrajectory(bool val);

			__declspec(property(get = getBenchmarkPoint, put = setBenchmarkPoint)) bool benchmarkPoint;
			bool getBenchmarkPoint() const;
			void setBenchmarkPoint(bool val);

			__declspec(property(get = getFittedLine, put = setFittedLine)) bool fittedLine;
			bool getFittedLine() const;
			void setFittedLine(bool val);

			__declspec(property(get = getRotationAngle, put = setRotationAngle)) bool rotationAngle;
			bool getRotationAngle() const;
			void setRotationAngle(bool val);

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};	
	}
}

rgRegisterSerializableClass(rg::rad::StaticOfflineResultDisplayParameter, rg::Object, 0);
