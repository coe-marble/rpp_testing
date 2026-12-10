# rpp_testing

Shared fixtures, test libraries, and mock workspaces for RPP packages.

`rpp init-home` registers the test schemas from `rpp_testing/plugin_types`
when the package is installed. Shared annotations and messages come from
`rpp_common/plugin_types`.

The precompiled C++ fixture includes the allocation and `hintSize` samples used by
`rpp_cpp`. Generate it with `scripts/build_rpp_autogen.sh` before packaging
`rpp_testing`; its generated sources and wrappers are installed as package data.
Consumer test builds use that installed fixture directly.
After a C++ plugin ABI change, regenerate the fixture against the rebuilt
workspace with `scripts/build_rpp_autogen.sh --local`.

The script also registers the C++ `test_capability` library required by
`rpp_cpp` builds with testing enabled. Its
`CapabilityConsumer` keeps a typed `ValueReader` across method calls.
`rpp_cpp` uses that fixture to exercise standalone loading and a callback
through the generated RPC adapters. The fixture covers scalars, structs,
lists, text, and data. Its plain provider interface is declared alongside the
plugin. The C++ and Python RPC tests exercise passing a `ValueReader` into
`CapabilityConsumer`, returning a new reader, and passing the original
reader back. The two interfaces have distinct types.
For managed consumers, finish outstanding calls before changing lifecycle state.
The proxy serves synchronous calls from the adapter's backend worker.

The bundled `TestInterfaceAll` fixture also checks interface returns from C++
to Python and from Python to C++. The returned proxy shares the existing RPC
connection, so releasing the original adapter leaves the returned object
usable while the connection stays open.

Documentation is maintained in `rpp_docs`:

- [Testing support](../../rpp_docs/docs/testing.md).
- [Test image](../../rpp_docs/docs/test-image.md).

[Read the guide on GitHub](https://github.com/coe-marble/rpp_docs/blob/develop/docs/testing.md).
