/**
 * @file        utils/polymorphic.hpp
 * @brief       Pre-c++26 implementation of std::polymorphic
 * @author      Justin Scott
 * @date        2026-12-06
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <common.hpp>

#include <type_traits>

namespace utils
{

///////////////////////////////////////////////////////////////////////////////
/// Represents an instance of a polymorphic value. Unlike std::unique_ptr, this
/// allows copying of the value
///
/// @tparam     T       Base class type
///
///////////////////////////////////////////////////////////////////////////////
template<class T>
class Polymorphic
    {
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Default constructor
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr explicit Polymorphic () = default;

    ///////////////////////////////////////////////////////////////////////////////
    /// Copy constructor
    ///
    /// @param[in]  other       Polymorphic instance to copy
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr implicit Polymorphic (const Polymorphic& other) :
        m_ptr (other.m_copy (*other.m_ptr)),
        m_copy (other.m_copy)
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Move constructor
    ///
    /// @param[in,out]  other       Object to move
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr implicit Polymorphic (Polymorphic&& other) noexcept :
        m_ptr (std::move (other.m_ptr)),
        m_copy (other.m_copy)
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Copy assignment operator
    ///
    /// @param[in]  other       Object to copy
    ///
    /// @return     Reference to this
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr Polymorphic& operator= (const Polymorphic& other)
        {
        if (&other != this)
            {
            m_ptr.reset (other.m_copy (*other.m_ptr));
            m_copy = other.m_copy;
            }

        return *this;
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Move assignment operator
    ///
    /// @param[in,out]  other       Object to move
    ///
    /// @return         Reference to this
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr Polymorphic& operator= (Polymorphic&& other) noexcept
        {
        if (&other != this)
            {
            m_ptr  = std::move (other.m_ptr);
            m_copy = other.m_copy;
            }

        return *this;
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor from an derived object type
    ///
    /// @tparam     U       Object type, must be T or subclass of T
    ///
    /// @param[in]  value   Value to copy
    ///
    ///////////////////////////////////////////////////////////////////////////////
    template<class U = T>
    constexpr explicit Polymorphic (U value)
        {
        static_assert (std::is_base_of_v<T, U> || std::is_same_v<T, U>,
                       "Must be derived from our base class");

        m_copy  = [] (const T& val) -> T* { return new U{ static_cast<const U&> (val) }; };
        m_ptr.reset (new U{ std::move (value) });
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Arrow operator overload
    ///
    /// @return     Underlying pointer
    ///
    ///////////////////////////////////////////////////////////////////////////////
    T* operator-> () { return m_ptr.get (); }

    ///////////////////////////////////////////////////////////////////////////////
    /// Arrow operator overload, const version
    ///
    /// @return     Underlying pointer
    ///
    ///////////////////////////////////////////////////////////////////////////////
    const T* operator-> () const { return m_ptr.get (); }

    ///////////////////////////////////////////////////////////////////////////////
    /// Dereference operator
    ///
    /// @return     Reference to the object this is managing
    ///
    ///////////////////////////////////////////////////////////////////////////////
    T& operator* () { return *m_ptr.get (); }

    ///////////////////////////////////////////////////////////////////////////////
    /// Dereference operator, const version
    ///
    /// @return     Reference to the object this is managing
    ///
    ///////////////////////////////////////////////////////////////////////////////
    const T& operator* () const { return *m_ptr.get (); }

private:
    ///////////////////////////////////////////////////////////////////////////////
    /// Copy function type
    ///
    /// @param[in]  value       Value to copy
    ///
    /// @return     Dynamically allocated copy of value
    ///
    ///////////////////////////////////////////////////////////////////////////////
    using copyFunc = T* (const T& value);

    copyFunc*           m_copy; ///< Function to make a copy of this object type
    std::unique_ptr<T>  m_ptr;
    };

} // namespace utils
