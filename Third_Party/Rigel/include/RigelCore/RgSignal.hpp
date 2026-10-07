#ifndef __RG_SIGNAL_SLOT2__
#define __RG_SIGNAL_SLOT2__

#include <cstddef>
#include <type_traits>
#include "RgThreadSync.h"




// The following is used for making variadic type lists for binding member functions and their
// parameters.
namespace rg
{
	namespace details
	{
		template <std::size_t... Ns>
		class Seq {};

		template <std::size_t N, std::size_t... Ns>
		class MakeSeq : public MakeSeq<N - 1, N - 1, Ns...> {};

		template <std::size_t... Ns>
		class MakeSeq<0, Ns...> : public Seq<Ns...> {};

		template <std::size_t>
		class Placeholder {};

		template <bool...>
		struct BoolPack {};

		template <bool... Bs>
		struct AllTrue : std::is_same<BoolPack<Bs..., true>, BoolPack<true, Bs...>> {};


		template <typename T>
		class VoidableFunction {
		public:
			using func = std::function<void(T)>;
		};

		// Specialization for void return types.
		template <>
		class VoidableFunction<void> {
		public:
			using func = std::function<void()>;
		};
	}
}


// std::bind uses std::is_placeholder to detect placeholders for unbounded arguments, so it must be
// overridden to accept the custom sigs::Placeholder type.
namespace std {

	template <size_t N>
	class is_placeholder<rg::details::Placeholder<N>> : public integral_constant<std::size_t, N + 1> {
	};

} // namespace std





namespace rg {

	// When a member function has muliple overloads and you need to use just one of them.
	// Example:
	// signal.connect(&instance, sigs::Use<int, float>::overloadOf(&ThClass::func));
	
	template <typename... Args>
	struct Use {
		template <typename Cls, typename Ret>
		static auto overloadOf(Ret(Cls::*MembFunc)(Args...))
		{
			return MembFunc;
		}
	};

	
	class SigConnection {
		template <typename, typename> friend class Signal;
	public:
		SigConnection(const std::wstring& tag = L"") : tag_(tag) {} // 생성자 추가
		void disconnect() { if (deleter) deleter(); }
		const std::wstring& tag() const { return tag_; } // 태그 획득 API

	private:
		std::function<void()> deleter;
		std::wstring tag_; // 연결 식별자 저장
	};

	using SigConnectionPtr = std::shared_ptr<SigConnection>;


	class SigConnectionContainer {
	public:
		SigConnectionContainer() = default;

		// RAII: 객체 소멸 시 모든 연결을 안전하게 해제
		virtual ~SigConnectionContainer() {
			disconnectAll();
		}

		// 1. += 연산자를 이용한 간결한 추가 (Tag 내재화 활용)
		// 사용 예: m_connections += view->evUI_BtnCalc.connect(this, &Presenter::OnCalc, "CalcBtn");
		void operator+=(SigConnectionPtr conn) {
			if (!conn) return;

			std::lock_guard<std::mutex> lock(mutex_);
			const std::wstring& tag = conn->tag();

			if (!tag.empty()) {
				// 동일한 태그가 이미 있다면 기존 연결은 해제 후 교체 (중복 연결 방지)
				auto it = connections_.find(tag);
				if (it != connections_.end()) {
					if (it->second) it->second->disconnect();
				}
				connections_[tag] = conn;
			}
			else {
				anonymousConnections_.push_back(conn);
			}
		}

		// 2. 특정 태그(ID)를 지정하여 즉시 해제
		// 사용 예: m_connections.disconnect("CalcBtn");
		void disconnect(const std::wstring& tag) {
			std::lock_guard<std::mutex> lock(mutex_);
			auto it = connections_.find(tag);
			if (it != connections_.end()) {
				if (it->second) it->second->disconnect();
				connections_.erase(it);
			}
		}

		// 3. 접두사를 이용한 그룹 단위 해제 (예: "evM_*" 관련 모든 연결 해제)
		void disconnectByPrefix(const std::wstring& prefix) {
			std::lock_guard<std::mutex> lock(mutex_);
			for (auto it = connections_.begin(); it != connections_.end(); ) {
				if (it->first.find(prefix) == 0) { // prefix로 시작하는지 확인
					if (it->second) it->second->disconnect();
					it = connections_.erase(it);
				}
				else {
					++it;
				}
			}
		}

		// 4. 모든 연결 해제
		void disconnectAll() {
			std::lock_guard<std::mutex> lock(mutex_);
			for (auto& pair : connections_) {
				if (pair.second) pair.second->disconnect();
			}
			for (auto& conn : anonymousConnections_) {
				if (conn) conn->disconnect();
			}
			connections_.clear();
			anonymousConnections_.clear();
		}

		// 5. 현재 관리 중인 연결 개수 확인 (디버깅용)
		size_t getConnectionCount() const {
			std::lock_guard<std::mutex> lock(mutex_);
			return connections_.size() + anonymousConnections_.size();
		}

		// 6. 특정 태그가 현재 연결되어 있는지 확인
		bool isConnected(const std::wstring& tag) const {
			std::lock_guard<std::mutex> lock(mutex_);
			return connections_.find(tag) != connections_.end();
		}

	private:
		// Tag를 키로 하여 SigConnectionPtr 관리
		std::unordered_map<std::wstring, SigConnectionPtr> connections_;
		std::vector<SigConnectionPtr> anonymousConnections_;
		mutable std::mutex mutex_;

		// 복사 방지 (관리 객체이므로 복사 시 소유권 문제가 생길 수 있음)
		SigConnectionContainer(const SigConnectionContainer&) = delete;
		SigConnectionContainer& operator=(const SigConnectionContainer&) = delete;
	};


	
	class SigScopedConnection {
		template <typename, typename>
		friend class Signal;

	public:
		SigScopedConnection() {
			conn = nullptr;
		}
		SigScopedConnection(SigConnectionPtr conn_) {
			conn = conn_;
		}
		~SigScopedConnection() { disconnect(); }

		void operator=(SigConnectionPtr conn_)
		{
			conn = conn_;
		}


		void disconnect()
		{
			if (conn)
			{
				conn->disconnect();
				conn = nullptr;
			}
		}
	private:
		SigConnectionPtr conn;
	};
	
	template <typename mt_policy, typename Signature>
	class Signal;

	/**
	 * @brief 지정한 동기화 정책으로 listener 연결과 통지를 제공하는 signal입니다.
	 * @tparam mt_policy 연결 목록을 보호할 동기화 정책입니다.
	 * @tparam Ret listener 반환 형식입니다.
	 * @tparam Args listener 인자 형식입니다.
	 * @ingroup CoreClass
	 */
	template <typename mt_policy, typename Ret, typename... Args>
	class Signal<mt_policy, Ret(Args...)>
	{
		using Slot = std::function<Ret(Args...)>;

		class Entry 
		{
		public:
			Entry(const Slot &slot, SigConnectionPtr conn, const std::wstring& tag = L"") : slot_(slot), conn_(conn), signal_(nullptr), tag_(tag)	{}

			Entry(Slot &&slot, SigConnectionPtr conn, const std::wstring& tag = L"") : slot_(std::move(slot)), conn_(conn), signal_(nullptr), tag_(tag){}

			Entry(Signal *signal, SigConnectionPtr conn, const std::wstring& tag = L"") : conn_(conn), signal_(signal), tag_(tag){}

			const std::wstring& tag() const { return tag_; }

			const Slot &slot() const{return slot_;}

			Signal *signal() const{return signal_;}

			SigConnectionPtr conn() const{	return conn_;}

		private:
			Slot slot_;
			SigConnectionPtr conn_;
			Signal *signal_;
			std::wstring tag_; // 디버깅용 태그
		};

		using Cont = std::vector<Entry>;

		// 각 인자를 lvalue 로도 slot 에 전달할 수 있으면 여러 slot 에 반복 통지해도 안전하다.
		// 이동 전용 형식(unique_ptr 등)이나 rvalue 참조 인자는 거짓이 되어 기존 완벽 전달 경로를 유지한다.
		template <typename... CallArgs>
		struct RepeatableArgs
			: details::AllTrue<std::is_convertible<CallArgs&, Args>::value...> {};

	public:
		using ReturnType = Ret;
		using SlotType = Slot;
		Signal(){}

		virtual ~Signal(){
			std::lock_guard<mt_policy> lock(entriesMutex);
			for (auto &entry : entries) {
				auto conn = entry.conn();
				if (conn) {
					conn->deleter = nullptr;
				}
			}
		}

		Signal(const Signal &rhs)
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			std::lock_guard<mt_policy> lock2(const_cast<Signal &>(rhs).entriesMutex);
			entries = rhs.entries;
		}

		Signal &operator=(const Signal &rhs)
		{
			std::lock_guard<mt_policy> lock1(entriesMutex);
			std::lock_guard<mt_policy> lock2(const_cast<Signal &>(rhs).entriesMutex);
			entries = rhs.entries;
			return *this;
		}

		Signal(Signal &&rhs) = default;

		Signal &operator=(Signal &&rhs) = default;

		SigConnectionPtr connect(const Slot &slot, const std::wstring& tag = L"")
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			auto conn = makeConnection(tag);
			entries.emplace_back(Entry(slot, conn, tag));
			return conn;
		}

		SigConnectionPtr connect(Slot &&slot, const std::wstring& tag = L"")
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			auto conn = makeConnection(tag);
			entries.emplace_back(Entry(std::move(slot), conn, tag));
			return conn;
		}

		template <typename Instance, typename MembFunc>
		SigConnectionPtr connect(Instance *instance, MembFunc Instance::*mf, const std::wstring& tag = L"")
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			auto slot = bindMf(instance, mf);
			auto conn = makeConnection(tag);
			entries.emplace_back(Entry(slot, conn, tag));
			return conn;
		}

		/// Connecting a signal will trigger all of its slots when this signal is triggered.
		SigConnectionPtr connect(Signal &signal, const std::wstring& tag = L"")
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			auto conn = makeConnection(tag);
			entries.emplace_back(Entry(&signal, conn, tag));
			return conn;
		}

		void clear()
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			auto end = entries.end();
			for (auto it = entries.begin(); it != end; it++) {
				auto conn = it->conn();
				if (conn) {
					conn->deleter = nullptr;
				}
			}
			entries.clear();
		}

		void disconnect(SigConnectionPtr conn = nullptr)
		{
			if (!conn) {
				clear();
				return;
			}

			std::lock_guard<mt_policy> lock(entriesMutex);
			auto end = entries.end();
			for (auto it = entries.begin(); it != end; it++) {
				if (it->conn() == conn) {
					eraseEntry(it);
					break;
				}
			}
		}

		void disconnect(Signal &signal)
		{
			std::lock_guard<mt_policy> lock(entriesMutex);
			for (auto it = entries.begin(); it != entries.end(); ) {
				if (it->signal() == &signal) {
					it = eraseEntry(it);
				}
				else {
					++it;
				}
			}
		}

		bool hasConnection() const
		{
			return !entries.empty();
		}

		size_t getConnectionCount() const
		{
			std::lock_guard<mt_policy> lock(const_cast<Signal&>(*this).entriesMutex);
			return entries.size();
		}

		// 특정 태그가 포함되어 있는지 확인 (디버깅용)
		bool hasTag(const std::wstring& tag) const {
			std::lock_guard<mt_policy> lock(const_cast<Signal&>(*this).entriesMutex);
			for (const auto& e : entries) if (e.tag() == tag) return true;
			return false;
		}



		//void operator()(Args &&... args)
		//{
		//	std::lock_guard<mt_policy> lock(entriesMutex);
		//	for (auto &entry : entries) {
		//		auto *sig = entry.signal();
		//		if (sig) {
		//			(*sig)(std::forward<Args>(args)...);
		//		}
		//		else {
		//			entry.slot()(std::forward<Args>(args)...);
		//		}
		//	}
		//}

		void operator()(Args &&... args)
		{
			emit(std::forward<Args>(args)...);
		}

		template <typename... CallArgs>
		typename std::enable_if<
			sizeof...(CallArgs) == sizeof...(Args) &&
			details::AllTrue<std::is_convertible<CallArgs&&, Args>::value...>::value
		>::type operator()(CallArgs&&... args)
		{
			emit(std::forward<CallArgs>(args)...);
		}


		template <typename RetFunc, typename... CallArgs>
		typename std::enable_if<
			sizeof...(CallArgs) == sizeof...(Args) &&
			details::AllTrue<std::is_convertible<CallArgs&&, Args>::value...>::value
		>::type operator()(const RetFunc &retFunc, CallArgs&&... args)
		{
			static_assert(!isVoidReturn(), "Must have non-void return type!");
			emitReturn(retFunc, std::forward<CallArgs>(args)...);
		}

		/**
		 * @brief listener 예외를 각각 격리하면서 signal의 시작 시점 snapshot을 통지한다.
		 * @tparam CallArgs signal 인자에 변환 가능한 호출 인자 형식이다.
		 * @param args 각 listener에 전달할 인자이다.
		 * @return 직접 연결되거나 중첩된 signal에서 예외를 발생시킨 listener의 총 수이다.
		 * @throws 기반_예외 통지 준비 과정에서 발생한 예외를 변경하지 않고 호출자에게 전달한다.
		 * listener가 던진 예외는 전달하지 않고 실패 수에 포함한다.
		 * @note 통지는 호출 시작 시 복사한 연결 목록을 기준으로 한다. 통지 중 새로 연결한
		 * listener는 다음 호출부터 보이며, 실행 전에 해제된 연결은 건너뛴다. 일반 operator()의
		 * 첫 예외 전파 및 중단 의미는 변경하지 않는다. 기존 연결 객체의 동시 수명 보장 범위를
		 * 확장하지 않는다.
		 * @note 인자 전달 규약은 emit과 같다. 통지 대상이 하나면 완벽 전달하고, 둘 이상이면
		 * lvalue로 전달해 앞선 listener가 인자를 이동해 가지 못하게 한다. lvalue로 전달할 수
		 * 없는 형식(이동 전용, rvalue 참조)은 기존과 같이 완벽 전달한다.
		 */
		template <typename... CallArgs>
		typename std::enable_if<
			sizeof...(CallArgs) == sizeof...(Args) &&
			details::AllTrue<std::is_convertible<CallArgs&&, Args>::value...>::value,
			size_t
		>::type emitEachIsolated(CallArgs&&... args)
		{
			return emitEachIsolatedImpl(std::forward<CallArgs>(args)...);
		}

	private:
		template <typename... CallArgs>
		void emit(CallArgs&&... args)
		{
			std::vector<Entry> snapshot;
			{
				// 1. 최소한의 시간만 Lock을 잡고 복사본 생성
				std::lock_guard<mt_policy> lock(entriesMutex);
				if (entries.empty()) return;
				snapshot = entries;
			}

			// 2. Lock을 해제한 상태에서 순회 (Deadlock 및 Iterator 가변성 방지)
			emitSnapshot(snapshot,
				std::integral_constant<bool, RepeatableArgs<CallArgs...>::value>(),
				std::forward<CallArgs>(args)...);
		}

		// 반복 전달이 가능한 경우: 통지 대상이 하나뿐일 때만 완벽 전달하고,
		// 둘 이상이면 lvalue로 넘겨 앞선 slot이 인자를 이동해 가지 못하게 한다.
		template <typename... CallArgs>
		void emitSnapshot(Cont& snapshot, std::true_type, CallArgs&&... args)
		{
			if (snapshot.size() == 1) {
				emitForwarding(snapshot, std::forward<CallArgs>(args)...);
				return;
			}

			for (auto& entry : snapshot) {
				// 연결이 유효한지 확인 (실행 직전에 해제되었을 수 있음)
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;

				auto* sig = entry.signal();
				if (sig) {
					sig->emit(args...); // 이름 있는 lvalue 이므로 이동이 일어나지 않는다.
				}
				else {
					// [디버깅 팁] 필요시 여기서 entry.tag()를 로그로 남길 수 있습니다.
					entry.slot()(args...);
				}
			}
		}

		// lvalue로 전달할 수 없는 형식(이동 전용, rvalue 참조)은 기존 동작을 유지한다.
		template <typename... CallArgs>
		void emitSnapshot(Cont& snapshot, std::false_type, CallArgs&&... args)
		{
			emitForwarding(snapshot, std::forward<CallArgs>(args)...);
		}

		template <typename... CallArgs>
		void emitForwarding(Cont& snapshot, CallArgs&&... args)
		{
			for (auto& entry : snapshot) {
				// 연결이 유효한지 확인 (실행 직전에 해제되었을 수 있음)
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;

				auto* sig = entry.signal();
				if (sig) {
					sig->emit(std::forward<CallArgs>(args)...);
				}
				else {
					// [디버깅 팁] 필요시 여기서 entry.tag()를 로그로 남길 수 있습니다.
					entry.slot()(std::forward<CallArgs>(args)...);
				}
			}
		}

		template <typename RetFunc, typename... CallArgs>
		void emitReturn(const RetFunc& retFunc, CallArgs&&... args)
		{
			std::vector<Entry> snapshot;
			{
				std::lock_guard<mt_policy> lock(entriesMutex);
				if (entries.empty()) return;
				snapshot = entries;
			}

			emitReturnSnapshot(snapshot, retFunc,
				std::integral_constant<bool, RepeatableArgs<CallArgs...>::value>(),
				std::forward<CallArgs>(args)...);
		}

		template <typename RetFunc, typename... CallArgs>
		void emitReturnSnapshot(Cont& snapshot, const RetFunc& retFunc, std::true_type, CallArgs&&... args)
		{
			if (snapshot.size() == 1) {
				emitReturnForwarding(snapshot, retFunc, std::forward<CallArgs>(args)...);
				return;
			}

			for (auto& entry : snapshot) {
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;

				auto* sig = entry.signal();
				if (sig) {
					sig->emitReturn(retFunc, args...);
				}
				else {
					retFunc(entry.slot()(args...));
				}
			}
		}

		template <typename RetFunc, typename... CallArgs>
		void emitReturnSnapshot(Cont& snapshot, const RetFunc& retFunc, std::false_type, CallArgs&&... args)
		{
			emitReturnForwarding(snapshot, retFunc, std::forward<CallArgs>(args)...);
		}

		template <typename RetFunc, typename... CallArgs>
		void emitReturnForwarding(Cont& snapshot, const RetFunc& retFunc, CallArgs&&... args)
		{
			for (auto& entry : snapshot) {
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;

				auto* sig = entry.signal();
				if (sig) {
					sig->emitReturn(retFunc, std::forward<CallArgs>(args)...);
				}
				else {
					retFunc(entry.slot()(std::forward<CallArgs>(args)...));
				}
			}
		}

		// emitEachIsolated의 실제 구현이다. 중첩 signal 호출이 public 오버로드의 enable_if를
		// 다시 거치지 않도록 별도 진입점으로 둔다.
		template <typename... CallArgs>
		size_t emitEachIsolatedImpl(CallArgs&&... args)
		{
			std::vector<Entry> snapshot;
			{
				std::lock_guard<mt_policy> lock(entriesMutex);
				if (entries.empty()) return 0;
				snapshot = entries;
			}

			return emitEachIsolatedSnapshot(snapshot,
				std::integral_constant<bool, RepeatableArgs<CallArgs...>::value>(),
				std::forward<CallArgs>(args)...);
		}

		template <typename... CallArgs>
		size_t emitEachIsolatedSnapshot(Cont& snapshot, std::true_type, CallArgs&&... args)
		{
			if (snapshot.size() == 1) {
				return emitEachIsolatedForwarding(snapshot, std::forward<CallArgs>(args)...);
			}

			size_t failureCount = 0;
			for (auto& entry : snapshot)
			{
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;
				auto* sig = entry.signal();
				if (sig)
				{
					failureCount += sig->emitEachIsolatedImpl(args...);
					continue;
				}
				try
				{
					entry.slot()(args...);
				}
				catch (...)
				{
					++failureCount;
				}
			}
			return failureCount;
		}

		template <typename... CallArgs>
		size_t emitEachIsolatedSnapshot(Cont& snapshot, std::false_type, CallArgs&&... args)
		{
			return emitEachIsolatedForwarding(snapshot, std::forward<CallArgs>(args)...);
		}

		template <typename... CallArgs>
		size_t emitEachIsolatedForwarding(Cont& snapshot, CallArgs&&... args)
		{
			size_t failureCount = 0;
			for (auto& entry : snapshot)
			{
				if (entry.conn() && entry.conn()->deleter == nullptr) continue;
				auto* sig = entry.signal();
				if (sig)
				{
					failureCount += sig->emitEachIsolatedImpl(
						std::forward<CallArgs>(args)...);
					continue;
				}
				try
				{
					entry.slot()(std::forward<CallArgs>(args)...);
				}
				catch (...)
				{
					++failureCount;
				}
			}
			return failureCount;
		}

		SigConnectionPtr makeConnection(const std::wstring& tag)
		{
			auto conn = std::make_shared<SigConnection>(tag); // 태그 주입
			conn->deleter = [this, conn] { this->disconnect(conn); };
			return conn;
		}

		/// Expects entries container to be locked beforehand.
		typename Cont::iterator eraseEntry(typename Cont::iterator it)
		{
			auto conn = it->conn();
			if (conn) {
				conn->deleter = nullptr;
			}
			return entries.erase(it);
		}

		template <typename Instance, typename MembFunc, std::size_t... Ns>
		Slot bindMf(Instance *instance, MembFunc Instance::*mf, details::Seq<Ns...>)
		{
			return std::bind(mf, instance, details::Placeholder<Ns>()...);
		}

		template <typename Instance, typename MembFunc>
		Slot bindMf(Instance *instance, MembFunc Instance::*mf)
		{
			return bindMf(instance, mf, details::MakeSeq<sizeof...(Args)>());
		}

		static constexpr bool isVoidReturn()
		{
			return std::is_void<ReturnType>::value;
		}

		Cont entries;
		mt_policy entriesMutex;
	};
} // namespace sigs



template <class T> using RgSignal = rg::Signal<std::recursive_mutex, T>;
template <class T> using RgFastSignal = rg::Signal<rg::NullMutex, T>;
template <class T> using RgGlobalSignal = rg::Signal<rg::GlobalCriticalSection, T>;

#endif // SIGS_SIGNAL_SLOT_H
