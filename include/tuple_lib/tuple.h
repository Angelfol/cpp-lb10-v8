#ifndef TUPLE_LIB_TUPLE_H
#define TUPLE_LIB_TUPLE_H

#include <cstddef>
#include <iostream>
#include <ostream>
#include <type_traits>
#include <utility>

namespace tuple_lib {

/**
 * @brief Forward declaration of a simplified variadic tuple.
 *
 * The implementation stores values recursively: each non-empty Tuple keeps the
 * first element and privately inherits from Tuple<Tail...>.
 */
template <typename... Types>
class Tuple;

/**
 * @brief Specialization for an empty tuple.
 *
 * It has no data members and acts as the recursion base for Tuple<Head, Tail...>.
 */
template <>
class Tuple<> {
public:
    constexpr Tuple() noexcept = default;

    /// Returns the amount of stored elements.
    static constexpr std::size_t size() noexcept
    {
        return 0;
    }
};

/**
 * @brief Recursive tuple implementation for one or more values.
 *
 * @tparam Head Type of the first element.
 * @tparam Tail Types of the remaining elements.
 */
template <typename Head, typename... Tail>
class Tuple<Head, Tail...> : private Tuple<Tail...> {
public:
    using TailTuple = Tuple<Tail...>;

    constexpr Tuple() = default;
    constexpr Tuple(const Tuple&) = default;
    constexpr Tuple(Tuple&&) noexcept(std::is_nothrow_move_constructible_v<Head> &&
                                      (std::is_nothrow_move_constructible_v<Tail> && ...)) = default;
    constexpr Tuple& operator=(const Tuple&) = default;
    constexpr Tuple& operator=(Tuple&&) noexcept(std::is_nothrow_move_assignable_v<Head> &&
                                                 (std::is_nothrow_move_assignable_v<Tail> && ...)) = default;
    ~Tuple() = default;

    /// Constructs a tuple by forwarding each argument into its stored element.
    template <typename H, typename... T,
              typename = std::enable_if_t<sizeof...(T) == sizeof...(Tail)>>
    constexpr Tuple(H&& h, T&&... t)
        : TailTuple(std::forward<T>(t)...)
        , value_(std::forward<H>(h))
    {
    }

    /// Returns the first element.
    constexpr Head& head() noexcept
    {
        return value_;
    }

    /// Returns the first element for a const tuple.
    constexpr const Head& head() const noexcept
    {
        return value_;
    }

    /// Returns all elements except the first one.
    constexpr TailTuple& tail() noexcept
    {
        return static_cast<TailTuple&>(*this);
    }

    /// Returns all elements except the first one for a const tuple.
    constexpr const TailTuple& tail() const noexcept
    {
        return static_cast<const TailTuple&>(*this);
    }

    /// Returns the amount of stored elements.
    static constexpr std::size_t size() noexcept
    {
        return 1 + sizeof...(Tail);
    }

private:
    Head value_{};
};

template <typename... Args>
Tuple(Args...) -> Tuple<std::decay_t<Args>...>;

template <typename TupleType>
struct tuple_size;

template <typename... Types>
struct tuple_size<Tuple<Types...>> : std::integral_constant<std::size_t, sizeof...(Types)> {
};

template <typename TupleType>
inline constexpr std::size_t tuple_size_v = tuple_size<std::remove_cv_t<TupleType>>::value;

template <std::size_t Index, typename TupleType>
struct tuple_element;

template <typename Head, typename... Tail>
struct tuple_element<0, Tuple<Head, Tail...>> {
    using type = Head;
};

template <std::size_t Index, typename Head, typename... Tail>
struct tuple_element<Index, Tuple<Head, Tail...>> : tuple_element<Index - 1, Tuple<Tail...>> {
    static_assert(Index < 1 + sizeof...(Tail), "Tuple index is out of range");
};

template <std::size_t Index, typename TupleType>
using tuple_element_t = typename tuple_element<Index, std::remove_cv_t<TupleType>>::type;

namespace detail {

template <std::size_t Index, typename TupleType>
struct TupleGetter;

template <typename Head, typename... Tail>
struct TupleGetter<0, Tuple<Head, Tail...>> {
    static constexpr Head& get(Tuple<Head, Tail...>& tuple) noexcept
    {
        return tuple.head();
    }

    static constexpr const Head& get(const Tuple<Head, Tail...>& tuple) noexcept
    {
        return tuple.head();
    }
};

template <std::size_t Index, typename Head, typename... Tail>
struct TupleGetter<Index, Tuple<Head, Tail...>> {
    static_assert(Index < 1 + sizeof...(Tail), "Tuple index is out of range");

    using ValueType = tuple_element_t<Index, Tuple<Head, Tail...>>;

    static constexpr ValueType& get(Tuple<Head, Tail...>& tuple) noexcept
    {
        return TupleGetter<Index - 1, Tuple<Tail...>>::get(tuple.tail());
    }

    static constexpr const ValueType& get(const Tuple<Head, Tail...>& tuple) noexcept
    {
        return TupleGetter<Index - 1, Tuple<Tail...>>::get(tuple.tail());
    }
};

template <typename... Types, std::size_t... Indexes>
void print_tuple_impl(const Tuple<Types...>& tuple, std::ostream& out, std::index_sequence<Indexes...>)
{
    std::size_t printed = 0;
    out << '(';
    ((out << (printed++ == 0 ? "" : ", ") << get<Indexes>(tuple)), ...);
    out << ')';
}

} // namespace detail

/**
 * @brief Returns an element by zero-based index.
 *
 * An invalid index is rejected at compile time by static_assert.
 */
template <std::size_t Index, typename... Types>
constexpr decltype(auto) get(Tuple<Types...>& tuple) noexcept
{
    static_assert(Index < sizeof...(Types), "Tuple index is out of range");
    return detail::TupleGetter<Index, Tuple<Types...>>::get(tuple);
}

/**
 * @brief Returns an element by zero-based index from a const tuple.
 */
template <std::size_t Index, typename... Types>
constexpr decltype(auto) get(const Tuple<Types...>& tuple) noexcept
{
    static_assert(Index < sizeof...(Types), "Tuple index is out of range");
    return detail::TupleGetter<Index, Tuple<Types...>>::get(tuple);
}

/**
 * @brief Returns an element by zero-based index from an rvalue tuple.
 */
template <std::size_t Index, typename... Types>
constexpr decltype(auto) get(Tuple<Types...>&& tuple) noexcept
{
    static_assert(Index < sizeof...(Types), "Tuple index is out of range");
    return std::move(get<Index>(tuple));
}

/**
 * @brief Creates a Tuple and decays argument types similarly to std::make_tuple.
 */
template <typename... Args>
constexpr auto make_tuple(Args&&... args)
{
    return Tuple<std::decay_t<Args>...>(std::forward<Args>(args)...);
}

/**
 * @brief Prints all tuple elements in order using a fold expression.
 */
template <typename... Args>
void print_tuple(const Tuple<Args...>& tuple, std::ostream& out = std::cout)
{
    detail::print_tuple_impl(tuple, out, std::index_sequence_for<Args...>{});
}

} // namespace tuple_lib

#endif // TUPLE_LIB_TUPLE_H
