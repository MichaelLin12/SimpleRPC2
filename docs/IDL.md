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

`f32` and `f64` are machine-dependent. While there are many formats for floating point numbers, IEEE-754 is by far the most common on modern machines.

---

SimpleRPC2 does not support pointers as they allow for an unbounded amount of data. It does, however, support arrays due to their fixed size nature. The following array types are supported:

```
bool[N], char[N], i32[N], i64[N], u32[N], u64[N], f32[N], f64[N]
```

where `N` is a nonnegative integer.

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

in SimpleRPC2's IDL maps to c++ like this

```
struct Temp {
    long g[5];
    int d;
    char b;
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
Where anything in between `%{}%` is copy and pasted as is

## Encoding and Decoding

SimpleRPC2 expects to be used on a little-endian machine. While this may seem limiting, many x86 and Arm systems use little-endian. To enforce little-endian, use

```
static_assert(std::endian::native == std::endian::little)
```

