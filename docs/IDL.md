# Goal

The goal of this project is to build an interface design language that is efficient to process and to transmit. While the goal seems daunting, previous work in [Protobuf](https://protobuf.dev/), [FlatBuffers](https://flatbuffers.dev/), and [Cap'n Proto](https://capnproto.org/) helps reduce the climb. Just as important, tthe project stretches my systems programming skillset.

# Design

Protobuf, FlatBuffers, and Cap'n Proto each balance competing desires such as performance, backwards compatibility, ease of use, and language support. Those are tradeoffs made to fit a corporate environment, where speed and time to market are critical metrics. SimpleRPC2 does not live within those boundaries and does not value those desires. It primarly values performance.

Unlike other frameworks, It also aims to only use fixed size contiguous buffers with minimal indirection to support its internal IDL.


## Syntax

The primitive types supported by the IDL are

| Type  | Size    |
| ------| ------- |
| bool  | 1 byte  |
| char  | 1 byte  |
| i32   | 4 byte  |
| i64   | 8 byte  |
| u32   | 4 byte  |
| u64   | 8 byte  |
| f32   | 4 byte  |
| f64   | 8 byte  |

```
static_assert(sizeof(bool) == 1);
static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(int32_t) == 4);
static_assert(sizeof(uint32_t) == 4);
static_assert(sizeof(uint64_t) == 8);
static_assert(sizeof(int64_t) == 8);
static_assert(sizeof(float) == 4);
static_assert(sizeof(double) == 8);
```

`f32` and `f64` are machine-dependent. While there are many formats for floating point numbers, IEEE-754 is by far the most common on modern machines and is expected in SimpleRPC2.

```
static_assert(std::numeric_limits<float>::is_iec559());
static_assert(std::numeric_limits<double>::is_iec559());
```

---

SimpleRPC2 does not support pointers as they allow for an unbounded amount of data. It does, however, support arrays due to their fixed size nature. The following array types are supported:

```
bool[N], char[N], i32[N], i64[N], u32[N], u64[N], f32[N], f64[N]
```

where `N` is a nonnegative real integer.

---

A `Msg` as defined within SimpleRPC2 is a collection of primitives and/or arrays:

```
Msg Temp {
    bool a;
    char b;
    i32 d;
    i64 g[5];
};
```

Within SimpleRPC2, a `Msg` is the atomic unit to which all other functionality is built off of ie. it is not valid to have primitives unencapsulated by a `Msg` nor is it valid to have an array unencapsulated by a `Msg`.

**To keep things simple, the IDL does not support structs containing structs**


## Msg's

A specification of

```
Msg Temp {
    bool a;
    char b;
    i32 d;
    i64 g[5];
};
```

in SimpleRPC2's IDL maps to C++ like this

```
struct Temp {
    int64_t g[5];
    int32_t d;
    unsigned char b;
    bool a;
};
```

Here, the members in `Temp` are reordered to minimize padding by making the object as small as possible without ignoring alignment requirements.

`Temp` has an alignment of `8` bytes and size of `48` bytes. Use `sizeof` and `alignof` to verify.
and can be created and destroyed like this:

```
std::byte* memory = (std::byte*) std::malloc(sizeof(Temp));
Temp* a = std::construct_at(static_cast<Temp*>(memory));
...
std::destroy_at(a);
std::free(memory);
```

This works for the sending side. On the receiving side, the bytes represent an object even though by c++ standard specification, it isn't an object. To deal with this issue we can use `std::start_lifetime_as<T>(buf)`

```
auto* ptr = std::start_lifetime_as<Temp>(buf);
```

It should be noted that memory must be aligned properly; use `std::max_align_t` if necessary.


## RPC Protocol

An RPC function accepts a single `Msg` argument of arbitrary size or no argument. It returns a single `Msg` or it returns `void`. If a `void` return type is specified, no response message is sent from the server to the client for the given request.

```

Msg Hello{
    char[6];
}

Msg HelloReply{
    char[6];
}

func HelloWorld(arg: Hello) -> HelloReply %{
    ...
}%
```
Where anything in between `%{}%` is copy and pasted as is.

## Encoding and Decoding

SimpleRPC2 expects to be used on a little-endian machine. While this may seem limiting, many x86 and Arm systems use little-endian. To enforce little-endian, use

```
static_assert(std::endian::native == std::endian::little)
```

when compiling.

SimpleRPC2 aims to be a zero copy RPC protocol (or at least a minimal copy protocol). Therefore, a minimal amount of encoding and decoding should be done. Rather, there should be a heavy reliance on constructing objects within the message buffer through `std::construct_at`, destroying these objects through `std::destroy_at`, and reading them through `std::start_lifetime_as`.

This minimizes the amount of overhead needed be working to eliminate the of unnecessary copies made over the course of a process's lifetime.

Additionally, SimpleRPC2 wants to minimize the usage of memory within the buffer while also minimizing processing time, balancing minimization of processing time with minimization of bandwidth.

One of the ways SimpleRPC2 minimizes processing time is by aiming for a zero copy protocol as described above.

To minimize bandwidth, SimpleRPC2 employs a few strategies. First, it aims to minimize the size of each `Msg`. Take for example,

```
Msg Temp {
    bool a;
    i64 b;
    bool c;
    i32 d;
    char e;
    i64 f;
};
```
The size of `Temp` as is $1 + 7 + 8 + 1 + 3 + 4 + 1 + 7 + 8 = 40$ bytes. This, however, is not the most memory efficient way to order a `Msg`. Instead, an order of 

```
Msg Temp {
    i64 f;
    i64 b;
    i32 d;
    char e;
    bool a;
    bool c;
};
```

Is the most memory efficient as it minimizes the size of the `Msg` by minimizing the amount of padding needed; $8 + 8 + 4 + 1 + 1 + 1 + 1 = 24$.

In the second example there is only 1 byte of padding while in the first there is 17 bytes of padding. To see how this is done, refer to [Memory layout](memory-layout.md)

Another way to reduce bandwidth is to use a lookup table to relate each function name to a `uint16_t` number. Instead of sending a variable amount of data over the wire, SimpleRPC2 sends 2 bytes of data representing the function name to the server.

**It is unlikely to have more than 2^16 - 1 different functions.**

Overall, this means that the message layout internally consists of a

`std::size_t size` followed by a `std::uint16_t fname` followed by a `Msg`. Correct alignment between these objects should be assumed. 
