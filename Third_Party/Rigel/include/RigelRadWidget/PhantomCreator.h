#pragma once



namespace rg
{

	namespace rad
	{
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);
		rgPointerDeclaration(IPhantomCreator);
		rgPointerDeclaration(HelicalPhantomCreator);

		class RIGELRADWIDGET_API IPhantomCreator
		{
		public:
			using PhantomTypePtr = OfflineGeoCalibrationPhantomPtr;

		public:
			IPhantomCreator(){}
			virtual ~IPhantomCreator(){}

			virtual PhantomTypePtr createPhantom() const = 0;
		};


		class RIGELRADWIDGET_API HelicalPhantomCreator : public IPhantomCreator
		{
		public:
			using Self = HelicalPhantomCreator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(HelicalPhantomCreator);

		public:
			HelicalPhantomCreator();
			virtual ~HelicalPhantomCreator();
			virtual PhantomTypePtr createPhantom() const;

		public:
			float trajectoryRadius;
			float numberOfBalls;
			int numberofBallsPerTurn;
			float ballPitchZ;
			float startAngle;
			float ballRadius;
			bool rotateCW;

		public:
			bool isIECGeometry;
		};


	}
}
