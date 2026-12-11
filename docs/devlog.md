### Lessons learned
- **PCH:** only put stable headers in it. Every change rebuilds the whole engine.
- **Typos in compile definitions fail silently.** `MOON_VERION_MINOR` was
  defined without complaint; the error only showed up later in the C++ code.
- **`#elifdef` is C++23.** In C++20 use `#elif defined(...)`.
- **Always add an `#else` branch** so a function can't end without a `return`.
- **`std::format` returns a `std::string`.** Use `.c_str()` for C APIs, but never
  keep the pointer from a temporary (dangling pointer).
- **Include via `<moon/...>`**, not relative paths. That's what the include dirs are for.
- **Watch filename casing.** Windows doesn't care, Linux CI will.
