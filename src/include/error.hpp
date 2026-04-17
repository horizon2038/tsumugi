#ifndef TSUMUGI_ERROR_HPP
#define TSUMUGI_ERROR_HPP

#include <string>

namespace tsumugi
{
    template<typename E>
    inline constexpr auto error_to_string(E error) -> std::string
    {
        return "Undefined error";
    }
}
#endif
