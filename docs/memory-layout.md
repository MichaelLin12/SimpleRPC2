# Optimizing memory layout

There are muliple ways to ensure that the memory layout of a struct is efficent such that it reduces padding while also maintaining processor performance. We explore a few ways here:

---

Lets say we have the following members

```
uint32_t id;
std::size_t len;
uint8_t flags;
```

each wrapped in its own struct

```
struct IDField{
    uint32_t id;
};

struct LenField{
    std::size_t len;
};

struct FlagsField{
    uint8_t flags;
};
```

and we want them inside of a struct named `Packet`, ordered by alignment from largest to smallest.

First we define a custom list

```
template <class... Ts> 
struct TypeList {};
```

This will eventually wrap the fields in `Packet` like this:

```
TypeList<IDField, LenField, FlagsField>
```

Now, we define two helpers `Prepend` and `Insert`:

```
template <class T, class List, typename... Ts> 
struct Prepend{};

template <class T, typename... Ts> 
struct Prepend<T, TypeList<Ts...>>{
    using type = TypeList<T, Ts...>;
};

template <class T, class Sorted> 
struct Insert;

template <class T>
struct Insert<T, TypeList<>> { 
    using type = TypeList<T>; 
};


template <class T, class Head, class... Tail>
requires (alignof(T) <= alignof(Head))
struct Insert<T, TypeList<Head, Tail...>> {
    using Rest = typename Insert<T, TypeList<Tail...>>::type;
    using type = typename Prepend<Head, Rest>::type;
};

template <class T, class Head, class... Tail>
requires (alignof(T) > alignof(Head))
struct Insert<T, TypeList<Head, Tail...>> {
    using type = TypeList<T,Head,Tail...>;
};
```

Notice the position a field is being inserted to is based on its alignent. We then need a way to sort the members of `Packet`:

```
template <class List> 
struct Sort{};

template <> 
struct Sort<TypeList<>>{
    using type = TypeList<>;
};


template <typename Head, typename... Tail> 
struct Sort<TypeList<Head, Tail...>>{
    using Rest = typename Sort<TypeList<Tail...>>::type;
    using type = typename Insert<Head, Rest>::type;
};
```
Although there are better ways to sort, insertion sort should do for our purposes. Next, we can use our sorted `TypeList` to create `Packet`:

```
template <class... Fields>
struct Record : Fields... {};

template <class List> 
struct ToRecord;

template <class... Fields> 
struct ToRecord<TypeList<Fields...>>{
    using type = Record<Fields...>;
};

using Fields = TypeList<IdField, LenField, FlagsField>;
using Packet = typename ToRecord<typename Sort<Fields>::type>::type;
```

Lastly, we ensure that `Packet` is well formed 

```
template<typename T>
concept isFitForRPC = std::is_trivially_copyable_v<T> && requires(T* a){
    {std::start_lifetime_as<T>(a)}->std::same_as<T*>;
    {std::construct_at(a)}->std::same_as<T*>;
    std::destroy_at(a);
};

static_assert(isFitForRPC<Packet>);
```
---

The above version loosely follows [this article](https://mitra.stanford.edu/kundaje/atwang/gp_mouse/software/boost/boost_1_79_0/libs/mp11/doc/html/simple_cxx11_metaprogramming.html) and some of the ideas it conceives of.

However, this was written back in **c++11** and we are now on **c++23**. Therefore some improvements can be made.

...

---
Static reflection in the STL exists in c++26. This means that the code can be further modernized to use to leverage the STL rather than relying soley on the ideas drawn up in Boost.

[Magic Get](https://github.com/boostorg/pfr) provides basic reflection syntax and can be combined with metaprogramming to improve serialization.
