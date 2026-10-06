#pragma once
#include <type_traits>
#include <stdexcept>
#include <utility>

namespace rg
{
	template<typename... Types>
	class Variant;

	template<typename T>
	class Variant<T>
	{
	public:
		Variant() : m_value() {}
		Variant(T val) : m_value(val) {}
		
		T get() const { return m_value; }

		template<typename Visitor>
		auto visit(Visitor&& visitor)->decltype(std::forward<Visitor>(visitor)(get())) {
			return std::forward<Visitor>(visitor)(m_value);
		}

	private:
		const T m_value;
	};

	template<typename T, typename... Types>
	class Variant<T, Types...> : public Variant<Types...>
	{
	public:
		Variant() : Variant<Types...>(), m_value(), m_active(false) {}
		Variant(T val) : Variant<Types...>(), m_value(val), m_active(true) {}
		template<typename U>
		Variant(U val) : Variant<Types...>(val), m_value(), m_active(false) {}

		T get() const { return m_value; }
		bool getActive() const { return m_active; }

		template<typename Visitor>
		auto visit(Visitor&& visitor)->decltype(std::forward<Visitor>(visitor)(get())) {
			if (m_active)
				return std::forward<Visitor>(visitor)(m_value);
			else
				return Variant<Types...>::visit(std::forward<Visitor>(visitor));
		}

	private:
		const T m_value;
		const bool m_active;
	};

	template<typename Visitor, typename T>
	inline auto visit(Visitor&& visitor, Variant<T>& variant)->decltype(std::forward<Visitor>(visitor)(variant.get()))
	{
		return std::forward<Visitor>(visitor)(variant.get());
	}

	template<typename Visitor, typename T, typename... Types>
	inline auto visit(Visitor&& visitor, Variant<T, Types...>& variant)->decltype(std::forward<Visitor>(visitor)(variant.get()))
	{
		if (variant.getActive())
			return std::forward<Visitor>(visitor)(variant.get());
		else
			return rg::visit(std::forward<Visitor>(visitor), static_cast<Variant<Types...>&>(variant));
	}
}
