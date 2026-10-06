#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelCore/RgCommand.h"
#include "RgInteractor.h"
#include "RgGraphicContainer.h"
#include <vector>




namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(ImageDisplay);
		rgPointerDeclaration(ImageLayer);
		rgPointerDeclaration(GraphicBox);
		/// @ingroup VizClass
		/// @brief `DisplayProperty` 클래스의 전방 선언입니다.
		class DisplayProperty;
		/// @ingroup VizClass
		/// @brief `RulerProperty` 클래스의 전방 선언입니다.
		class RulerProperty;

		/// @ingroup VizEnum
		/// @brief `DisplayPyramidBuildMode` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class DisplayPyramidBuildMode
		{
			Lazy, ///< Lazy 옵션을 의미합니다.
			Precompute ///< Precompute 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `DisplayEngine` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class DisplayEngine
		{
			OpenGL, ///< OpenGL 옵션을 의미합니다.
			Direct2D ///< Direct2D 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스는 2D 이미지 표시, 레이어, 그래픽 객체, 사용자 상호작용을 연결하는 중심 표시 클래스입니다.
		/// @details
		/// 입력 이미지와 표시 속성, overlay graphic, interactor를 함께 관리하여 뷰어 화면에서 필요한 렌더링 흐름을 구성합니다.
		class RIGELVIZ_API ImageDisplay : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = ImageDisplay;
			rgNewMacro(ImageDisplay);
			rgClassNameMacro(ImageDisplay);


			/// @brief `New` 작업을 수행합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static ImageDisplayPtr New(const rg::String& name);

		public:
			/// @brief `ImageUpdatedEvent` 값을 저장합니다.
			RgFastSignal<void(rg::BufferedImage<2>*)> ImageUpdatedEvent;
			/// @brief `RangeUpdatedEvent` 값을 저장합니다.
			RgFastSignal<void(PixelMapType mapType)> RangeUpdatedEvent;
			/// @brief `DisplayTransformUpdatedEvent` 값을 저장합니다.
			RgFastSignal<void()> DisplayTransformUpdatedEvent;
			/// @brief `PropChangedEvent` 값을 저장합니다.
			RgFastSignal<void(const String& propName)> PropChangedEvent;
			/// @brief `RenderedEvent` 값을 저장합니다.
			RgFastSignal<void()> RenderedEvent;

		public:
			/// @brief `ImageDisplay` 객체가 보유한 리소스를 정리합니다.
			virtual ~ImageDisplay();

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(ImageDisplayPtr val) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(ImageDisplay* val) const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param src `src` 인자를 전달합니다.
			void copyOf(ImageDisplayPtr src);

		public:


			/// @brief `initialize` 초기화 작업을 수행합니다.
			/// @param hwnd `hwnd` 인자를 전달합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			void initialize(HWND hwnd, const RgSize2f& viewportSize);


			/// @brief `initialize` 초기화 작업을 수행합니다.
			/// @param hwnd `hwnd` 인자를 전달합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			/// @param windowRect `windowRect` 인자를 전달합니다.
			void initialize(HWND hwnd, const RgSize2f& viewportSize, const RgBox2f& windowRect);

			/// @brief `setDisplayEngine` 값을 설정합니다.
			/// @param engine `engine` 인자를 전달합니다.
			void setDisplayEngine(DisplayEngine engine);

			/// @brief `getDisplayEngine` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			DisplayEngine getDisplayEngine() const;


			/// @brief `cleanUp` 작업을 수행합니다.
			void cleanUp();


			/// @brief `initialized` 초기화 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool initialized() const;


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			void resize(const RgSize2f& viewportSize);


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			/// @param windowRect `windowRect` 인자를 전달합니다.
			void resize(const RgSize2f& viewportSize, const RgBox2f& windowRect);


			/// @brief `getHwnd` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			HWND getHwnd() const;

		public:


			/// @brief `getBackColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getBackColor() const;


			/// @brief `setBackColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBackColor(rgba val);


			/// @brief `setTexColorOrder` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTexColorOrder(TexColorOrder val);


			/// @brief `getTexColorOrder` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			TexColorOrder getTexColorOrder() const;


			/// @brief `antiAliasing` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool antiAliasing() const;


			/// @brief `antiAliasing` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void antiAliasing(bool val);


			/// @brief `getDisplayProperty` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			DisplayProperty* getDisplayProperty();


			/// @brief `getDisplayProperty` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const DisplayProperty* getDisplayProperty() const;

			/// @brief `getRulerProperty` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RulerProperty* getRulerProperty();

			/// @brief `getRulerProperty` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const RulerProperty* getRulerProperty() const;

			/// @brief `updateRulerProperty` 표시 상태를 갱신합니다.
			void updateRulerProperty();

			/// @brief `showRuler` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showRuler(bool val);

			/// @brief `isRulerVisible` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool isRulerVisible() const;

		public:


			/// @brief `pan` 작업을 수행합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void pan(const RgVec2f& delta);


			/// @brief `panTo` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			void panTo(const RgPoint2f& pt);


			/// @brief `getPan` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPan() const;


			/// @brief `zoom` 작업을 수행합니다.
			/// @param fixedPoint `fixedPoint` 좌표 값을 전달합니다.
			/// @param zoom `zoom` 인자를 전달합니다.
			void zoom(const RgPoint2f& fixedPoint, float zoom);


			/// @brief `zoom` 작업을 수행합니다.
			/// @param fixedPoint `fixedPoint` 좌표 값을 전달합니다.
			/// @param zoom `zoom` 인자를 전달합니다.
			void zoom(const RgPoint2f& fixedPoint, const RgSize2f& zoom);


			/// @brief `getZoom` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2f getZoom() const;


			/// @brief `getWindowOrg` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getWindowOrg() const;


			/// @brief `setWindowOrg` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWindowOrg(const RgPoint2f& val);


			/// @brief `getViewportOrg` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getViewportOrg() const;


			/// @brief `setViewportOrg` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setViewportOrg(const RgPoint2f& val);


			/// @brief `getWindowSize` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgSize2f& getWindowSize() const;


			/// @brief `setWindowSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWindowSize(const RgSize2f& val);


			/// @brief `getViewportSize` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgSize2f& getViewportSize() const;


			/// @brief `setViewportSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setViewportSize(const RgSize2f& val);


			/// @brief `setDisplayTransform` 값을 설정합니다.
			/// @param winOrg `winOrg` 인자를 전달합니다.
			/// @param winSize `winSize` 크기 또는 길이 값을 전달합니다.
			/// @param vpOrg `vpOrg` 인자를 전달합니다.
			/// @param vpSize `vpSize` 크기 또는 길이 값을 전달합니다.
			void setDisplayTransform(const RgPoint2f& winOrg, const RgSize2f& winSize, const RgPoint2f& vpOrg, const RgSize2f& vpSize);


			/// @brief `getImageSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2u getImageSize() const;


			/// @brief `getBoundingBox` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getBoundingBox() const;


			/// @brief `getCenter` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCenter() const;

		public:


			/// @brief `remapLinear` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void remapLinear(float minVal, float maxVal);


			/// @brief `linearMappingRange` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void linearMappingRange(float &minVal, float& maxVal);


			/// @brief `remapGamma` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param gamma `gamma` 인자를 전달합니다.
			void remapGamma(float minVal, float maxVal, float gamma);


			/// @brief `gammaMappingRange` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param gamma `gamma` 인자를 전달합니다.
			void gammaMappingRange(float &minVal, float& maxVal, float& gamma);

			/// @brief `remapPiecewiseLinear` 작업을 수행합니다.
			/// @param points `points` 좌표 값을 전달합니다.
			void remapPiecewiseLinear(const std::vector<RgPoint2f>& points);

			/// @brief `piecewiseLinearMappingPoints` 작업을 수행합니다.
			/// @param points `points` 좌표 값을 전달합니다.
			void piecewiseLinearMappingPoints(std::vector<RgPoint2f>& points) const;




			/// @brief `setDisplayIntensityRange` 값을 설정합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void setDisplayIntensityRange(const float& minVal, const float& maxVal);

			/// @brief `getDisplayIntensityRange` 값을 반환합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void getDisplayIntensityRange(float& minVal, float& maxVal);

			/// @brief `enableDisplayLod` 작업을 수행합니다.
			/// @param enable `enable` 인자를 전달합니다.
			void enableDisplayLod(bool enable);

			/// @brief `displayLodEnabled` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool displayLodEnabled() const;

			/// @brief `currentAdaptiveDisplayLevel` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int currentAdaptiveDisplayLevel() const;

			/// @brief `currentAdaptiveDisplayUsesRoi` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool currentAdaptiveDisplayUsesRoi() const;

			/// @brief `currentAdaptiveDisplayRect` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f currentAdaptiveDisplayRect() const;

			/// @brief `setDisplayPyramidBuildMode` 값을 설정합니다.
			/// @param mode `mode` 인자를 전달합니다.
			void setDisplayPyramidBuildMode(DisplayPyramidBuildMode mode);
			/// @brief `displayPyramidBuildMode` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			DisplayPyramidBuildMode displayPyramidBuildMode() const;



			/// @brief `getPixelMapType` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			PixelMapType getPixelMapType() const;


			/// @brief `setColorMap` 값을 설정합니다.
			/// @param colorMap `colorMap` 표시 색상 값을 전달합니다.
			void setColorMap(RgImage1rgbPtr colorMap);


			/// @brief `getColorMap` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const RgImage1rgbPtr getColorMap() const;

		public:


			/// @brief `processImage` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void processImage(const BufferedImage<2>::Pointer val);


			/// @brief `getImage` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			const BufferedImage<2>::Pointer getImage() const;

		public:


			/// @brief `getStaticGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerPtr getStaticGraphics();


			/// @brief `getInteractiveGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerPtr getInteractiveGraphics();


			/// @brief `getStaticGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerConstPtr getStaticGraphics() const;


			/// @brief `getInteractiveGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerConstPtr getInteractiveGraphics() const;

		public:


			/// @brief `getSelectionBox` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicBoxPtr getSelectionBox();


			/// @brief `setInteractingGraphic` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setInteractingGraphic(GraphicObjectPtr val);


			/// @brief `setSnapIndicator` 값을 설정합니다.
			/// @param devicePoint `devicePoint` 좌표 값을 전달합니다.
			/// @param visible `visible` 인자를 전달합니다.
			/// @param type `type` 인자를 전달합니다.
			void setSnapIndicator(const RgPoint2f& devicePoint, bool visible, SnapIndicatorType type = SnapIndicatorType::Generic);


			/// @brief `setHandleHighlight` 값을 설정합니다.
			/// @param graphic `graphic` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param visible `visible` 인자를 전달합니다.
			void setHandleHighlight(GraphicObjectPtr graphic, int handleId, bool visible);


			/// @brief `getInteractingGraphic` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getInteractingGraphic() const;



			/// @brief `getInteractingGraphicT` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			template <typename T>
			typename T::Pointer getInteractingGraphicT() const{
				return std::dynamic_pointer_cast<T>(getInteractingGraphic());
			}

		public:


			/// @brief `getTransform` 값을 반환합니다.
			/// @param fromSpace `fromSpace` 인자를 전달합니다.
			/// @param toSpace `toSpace` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgMatrix3x3f getTransform(const String& fromSpace, const String& toSpace) const;




			/// @brief `getCoordinateSpaceTree` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			CoordinateSpaceTree<2>& getCoordinateSpaceTree() const;


			/// @brief `getIndexToPhysicalTransform` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgMatrix3x3f& getIndexToPhysicalTransform() const;

		public:


			/// @brief `getInteractor` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			Interactor& getInteractor();


			/// @brief `getInteractor` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const Interactor& getInteractor() const;

		public:


			/// @brief `addLayer` 대상 객체를 추가합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param layer `layer` 표시 레이어 객체를 전달합니다.
			void addLayer(const String& name, ImageLayerPtr layer);


			/// @brief `removeLayer` 대상 객체를 제거합니다.
			/// @param name `name` 인자를 전달합니다.
			void removeLayer(const String& name);


			/// @brief `getLayer` 값을 반환합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerPtr getLayer(const String& name);


			/// @brief `getLayer` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerPtr getLayer(size_t idx);


			/// @brief `getLayer` 값을 반환합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerConstPtr getLayer(const String& name) const;


			/// @brief `getLayer` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerConstPtr getLayer(size_t idx) const;


			/// @brief `containLayers` 작업을 수행합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool containLayers(const String& name) const;


			/// @brief `numOfLayers` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfLayers() const;

		public:


			/// @brief `executeCommand` 명령 동작을 수행합니다.
			/// @param cmd `cmd` 인자를 전달합니다.
			void executeCommand(CommandPtr cmd);
			/// @brief `undoCommand` 명령 동작을 수행합니다.
			void undoCommand();
			/// @brief `redoCommand` 명령 동작을 수행합니다.
			void redoCommand();
			/// @brief `clearCommandHistory` 상태나 collection을 초기화합니다.
			void clearCommandHistory();

		public:


			/// @brief `render` 렌더링 작업을 수행합니다.
			/// @param sync `sync` 인자를 전달합니다.
			void render(bool sync = false);
			/// @brief `centerImage` 작업을 수행합니다.
			void centerImage();
			/// @brief `fitImage` 작업을 수행합니다.
			void fitImage();


			/// @brief `copyDisplayImage` 작업을 수행합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgImage2rgba::Pointer copyDisplayImage(RgMemType memType) const;


			/// @brief `copyDisplayImageRoi` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgImage2rgba::Pointer copyDisplayImageRoi(int x, int y, int width, int height, RgMemType memType) const;


			/// @brief `readRenderedImage` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgImage2rgba::Pointer readRenderedImage(int x, int y, int width, int height, RgMemType memType = RgMemHost);


			/// @brief `readFrameBuffer` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgImage2rgba::Pointer readFrameBuffer(int x, int y, int width, int height, RgMemType memType = RgMemHost);


			/// @brief `captureImage` 작업을 수행합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @param renderType `renderType` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgImage2rgba::Pointer captureImage(RgMemType memType = RgMemHost, OffscreenRenderType renderType = OffscreenRenderType::ImageAndGraphics);


			/// @brief `captureImage` 작업을 수행합니다.
			/// @param image `image` 이미지 객체 또는 이미지 데이터를 전달합니다.
			/// @param renderType `renderType` 인자를 전달합니다.
			void captureImage(RgImage2rgba::Pointer image, OffscreenRenderType renderType = OffscreenRenderType::ImageAndGraphics);

		public:


			/// @brief `getTransformAlignedGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerPtr getTransformAlignedGraphics();


			/// @brief `getTransformAlignedGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerConstPtr getTransformAlignedGraphics() const;

		public:


			/// @brief `getLock` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			std::shared_timed_mutex& getLock() const;

			/// @brief `getGraphics` 값을 반환합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerPtr getGraphics(ContainerType type);
			/// @brief `getGraphics` 값을 반환합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerConstPtr getGraphics(ContainerType type) const;

			/// @brief `hardwarePickingAvailable` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool hardwarePickingAvailable() const;

			/// @brief `beginGraphicManipulation` 작업을 수행합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			void beginGraphicManipulation(const std::vector<GraphicObjectPtr>& graphics);
			/// @brief `endGraphicManipulation` 작업을 수행합니다.
			void endGraphicManipulation();

			/// @brief `pickGraphicAtPixel` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param radius `radius` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr pickGraphicAtPixel(int x, int y, int radius = 0);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		public:
			/// @brief `forceLegacyDisplayImagePath` 작업을 수행합니다.
			/// @param enable `enable` 인자를 전달합니다.
			void forceLegacyDisplayImagePath(bool enable);
			/// @brief `forceLegacyDisplayImagePath` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool forceLegacyDisplayImagePath() const;
			/// @brief `enableAdaptiveDisplaySource` 작업을 수행합니다.
			/// @param enable `enable` 인자를 전달합니다.
			void enableAdaptiveDisplaySource(bool enable);
			/// @brief `adaptiveDisplaySourceEnabled` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool adaptiveDisplaySourceEnabled() const;
			/// @brief `enableDisplayPyramid` 작업을 수행합니다.
			/// @param enable `enable` 인자를 전달합니다.
			void enableDisplayPyramid(bool enable);
			/// @brief `displayPyramidEnabled` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool displayPyramidEnabled() const;
			/// @brief `enableDisplayRoi` 작업을 수행합니다.
			/// @param enable `enable` 인자를 전달합니다.
			void enableDisplayRoi(bool enable);
			/// @brief `displayRoiEnabled` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool displayRoiEnabled() const;
			/// @brief `setDisplayPyramidMaxLevels` 값을 설정합니다.
			/// @param levels `levels` 인자를 전달합니다.
			void setDisplayPyramidMaxLevels(int levels);
			/// @brief `displayPyramidMaxLevels` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int displayPyramidMaxLevels() const;



		private:
			ImageDisplay();
			ImageDisplay(const String& name);
			void drawGrid();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
