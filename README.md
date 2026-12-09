Numstore
========

**An embedded ACID database for arrays.**

Features:
---------
- Numstore is a **Single File Database**
- Numstore stores [**Variable Sized Arrays**](docs/why-numstore.md)
- There are [7 things you can do inside a database:](docs/query-language.md)
    1. `CREATE` a variable 
    2. `DELETE` a variable 
    3. `GET` a variable
    1. `INSERT` data into the middle of a variable's array
    2. `WRITE` data in the middle of a variable's array
    3. `READ` data in the middle of a variable's array
    4. `REMOVE` data in the middle of a variable's array
- Numstore is **ACID** with [transactions](docs/transactions-and-concurrency.md)
- Numstore has **no dependencies**
- Numstore has a simple [type system](docs/types.md)
- Numstore has a [Moderate Controlled AI Usage Policy](docs/ai-usage-policy.md)

Getting Started in Python 
-------------------------
Pynumstore is the easiest way to get started:

### Python From PyPi

```sh
pip install pynumstore
```

```python
import numpy as np
import pynumstore as ns

with ns.Database("prices.db") as db:
    db.execute("create prices f64")
    db.write("insert prices 0 3", np.array([1.5, 2.25, 3.75]))

    with db.begin() as tx:              # commits on success, rolls back on error
        tx.write("insert prices 3 2", [4.0, 5.0])

    print(db.read("read prices[0:]"))   # [1.5  2.25 3.75 4.   5.  ]
    print(db.read("read prices[0::2]")) # [1.5  3.75 5.  ]
```

### Python From Source

```sh
git clone https://github.com/NumstoreDB/Numstore
cd Numstore
python3 -m venv .venv && . .venv/bin/activate # Optional
pip install .
python samples/sample1_basic.py
```

Getting Started in C
--------------------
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

The install puts the header, the nine archives and `numstore.pc` under the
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
