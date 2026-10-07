#pragma once





namespace rg
{
	namespace rad
	{
		enum class RarMethod;

		/**
		 * @brief 투영 스택 전체에 링 아티팩트 저감을 적용하는 필터다.
		 *
		 * 입력 스택은 sinogram 단위(검출기 행 하나 = 폭 x 뷰)로 나뉘어 활성 계산 디바이스에
		 * 분배된다. in-place 연산이 가능하다 — 입력과 출력에 같은 이미지를 지정해도 된다.
		 * 별도의 출력을 지정하면 입력 스택은 바뀌지 않는다.
		 * @ingroup RadEx
		 */
		class RIGELRADEX_API RingArtifactReductionFilter : public Object
		{
		public:
			using Self = RingArtifactReductionFilter;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(RingArtifactReductionFilter);

		public:
			const Image<ushort, 3>* getInput() const;
			void setInput(Image<ushort, 3>* transmissionImage);

			const Image<ushort, 3>* getOutput() const;
			void setOutput(Image<ushort, 3>* transmissionImage);

			float getFilterStrength() const;
			void setFilterStrength(float val);

			/// sinogram 보정 방식이다. 기본값은 MeanCurveNormalization 이다.
			RarMethod getMethod() const;
			void setMethod(RarMethod val);

			/// SortingBased 전용 행 방향 median 창 크기다. 홀수 3~63 으로 보정된다.
			uint getSortMedianWindow() const;
			void setSortMedianWindow(uint val);

			/// SortingBased 전용 결함 열 검출 SNR 임계다. 검출된 결함 열에만 보정을 적용한다.
			/// 0 이면 검출 없이 모든 열에 적용한다. 음수는 0 으로 보정된다. 기본값은 3 이다.
			float getSortDefectSnr() const;
			void setSortDefectSnr(float val);

			bool getUnresponsivePixelCorrection() const;
			void setUnresponsivePixelCorrection(bool val);

			ushort getMaximumProjectionValue() const;
			void setMaximumProjectionValue(ushort val);

			void setComputationDevices(ComputationDevicesPtr devices);
			const ComputationDevicesPtr getComputationDevices() const;

			/**
			 * @brief 실행 준비를 마친다.
			 * @details 계산 디바이스 집합과 입력·출력 이미지가 모두 설정돼 있어야 하고,
			 *          입력과 출력의 크기가 같아야 한다. 디바이스 집합에 활성 디바이스가
			 *          하나도 없으면 예외를 던진다 — 실행할 수 있는 디바이스가 없는 상태다.
			 * @exception rg::RuntimeError 위 조건 중 하나라도 어긋난 경우.
			 */
			void initialize();
			void cleanUp();
			bool initialized() const;

		public:
			/**
			 * @brief 스택 전체에 링 아티팩트 저감을 적용한다. 반환 시점에 실행이 끝나 있다.
			 *
			 * @details 실행 중 @p stopEvent 가 set 되면 남은 sinogram 을 건너뛰고 반환하며,
			 *          이때 출력은 미완성이다. 취소 여부는 이 함수가 알려 주지 않으므로
			 *          **호출자가 execute() 뒤에 @p stopEvent 를 다시 검사해 판정한다.**
			 *
			 *          워커에서 발생한 예외는 병렬 영역 밖에서 호출자에게 다시 던져진다.
			 *          실패는 취소가 아니므로 @p stopEvent 를 건드리지 않는다 — 호출자는
			 *          예외로 실패를, @p stopEvent 로 취소를 구분한다.
			 *
			 *          활성 디바이스 수만큼 스레드를 요청하지만 그보다 적게 받아도 모든
			 *          sinogram 을 처리한다(일부 디바이스를 쓰지 않을 뿐이다).
			 *
			 * @param stopEvent 중단 요청 이벤트다. 호출자가 소유한다.
			 * @exception rg::RuntimeError initialize() 전에 호출한 경우.
			 */
			void execute(Win32Event& stopEvent);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			virtual ~RingArtifactReductionFilter();

		private:
			RingArtifactReductionFilter();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
