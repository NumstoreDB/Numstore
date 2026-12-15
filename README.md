Numstore
========

**An embedded ACID database for arrays.**

Features:
---------
- Numstore is a **Single File Database**
- Numstore stores [**Variable Sized Arrays**](https://docs.numstore.org/docs)
- There are [7 things you can do inside a database:](https://docs.numstore.org/docs/query-language)
    1. `CREATE` a variable 
    2. `DELETE` a variable 
    3. `GET` a variable
    1. `INSERT` data into the middle of a variable's array
    2. `WRITE` data in the middle of a variable's array
    3. `READ` data in the middle of a variable's array
    4. `REMOVE` data in the middle of a variable's array
- Numstore is **ACID** with [transactions](https://docs.numstore.org/docs/transactions-and-concurrency)
- Numstore has **no dependencies**
- Numstore has a simple [type system](https://docs.numstore.org/docs/types)
- Numstore has a [Moderate Controlled AI Usage Policy](https://docs.numstore.org/docs/ai-usage-policy)

Getting Started
---------------

> [pynumstore](https://github.com/NumstoreDB/pynumstore) is usually an easier
> first start for non C developers.

From the repository root:

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
./build/release/bin/ns_sample1_basic_crud
```

To compile a program of your own against it:

```sh
cmake --install build/release --prefix "$HOME/.local"
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig"
cc -std=c11 myprog.c $(pkg-config --cflags --libs numstore) -o myprog
```

The install puts the header, the ten archives and `numstore.pc` under the
prefix. `pkg-config` gives the include path and the archives in link order, and
`-pthread -lm` on Linux. For a debug build, use
`-B build/debug -DCMAKE_BUILD_TYPE=Debug` instead.

Contributing
------------

Contributions are welcome, but I don't have the bandwidth to make the process
easy yet (something I'm working on). File a GitHub issue for bugs, feature
requests or questions. Issues that are easy to pick up are labeled `good first
issue`.

License
-------

Apache 2.0. See [LICENSE](LICENSE).
