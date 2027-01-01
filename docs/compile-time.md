# Compile Time Hashing

Using [frozen](https://github.com/serge-sans-paille/frozen), We can hash each function string to a `uint16_t` integer. This saves space on the wire, decreasing bandwidth usage.


```
#include <frozen/unordered_map.h>
#include <frozen/string.h>
#include <utility>
#include <cstdint>
#include <type_traits>

template <typename Goal, typename... Args>
constexpr decltype(auto) check_type(Args... args){
    const auto result = ( ... && std::is_same<Goal, decltype(args)>::value);
    return result;
}

template <typename... strs>
consteval decltype(auto) generate_pairs(strs... args){
    static_assert(check_type<const char*>(args...));
    
    return []<std::size_t... I, typename... Args>
        (std::index_sequence<I...>, Args&&... args){

            // Map each string argument to a unique uint16_t index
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
Note that this piece of code is only designed to work with string literals. 
# Generating a dispatch table at compile time

Previously, we successfully hashed each function to a unique integer, allowing us to send a fixed width type rather than a variable width type. Now, we need to correlate each `uint16_t` to their respective RPC function. 

## Type Erasure

Following [this](https://vittorioromeo.com/index/blog/passing_functions_to_functions.html), each RPC function is wrapped inside of a `Handler` object.

```
template <auto Fn, typename Ret, typename Arg>
Message stub(const Message& request){
    ...
};

template <auto Fn, typename Ret, typename Arg>
constexpr auto pick() {
    return stub<Fn, Ret, Arg>;
}
```

which then can be used like this:

```
std::flat_map<uint16_t,Message(*)(const Message&)> table{
    {0,pick<add,int,int>()}
};
```

this gives us a way to build a table to correlate function hash numbers to their respective functions on the server side

