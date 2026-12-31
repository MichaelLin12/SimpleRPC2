# Compile Time Hashing

Using [frozen](https://github.com/serge-sans-paille/frozen), We can hash each function string to a `uint16_t` integer. This saves space on the wire, decreasing bandwidth usage.


```
#include <frozen/unordered_map.h>
#include <frozen/string.h>
#include <utility>
#include <cstdint>

template <typename... strs>
constexpr decltype(auto) generate_pairs(strs... args){
    return []<std::size_t... I, typename... Args>
        (std::index_sequence<I...>, Args&&... args){
            return frozen::unordered_map<frozen::string,std::uint16_t,sizeof...(args)>{
                {frozen::string{args},I}...
            };
        }(std::make_index_sequence<sizeof...(args)>(),std::forward<Args...> args...);
}
```

An example usage would look like

```
constexpr auto m = generate_pairs("a", "b", "c");
static_assert(m.at("b") == 1);
```

# Generating a dispatch table at compile time

Previously, we successfully hashed each function to a unique integer, allowing us to send a fixed width type rather than a variable width type. Now, we need to correlate each `uint16_t` to their respective RPC function. 

# Type Erasure
