# Moonshine Engine – Devlog

A one-year journey to build a C++20 / OpenGL 4.6 game engine from scratch.

---

## 2026-12-11 (Fri) – Kickoff, repo & build system

- Planned the year on a Trello board, picked the name **Moonshine** (namespace `moon::`).
- Repo layout, `.gitignore`, `.gitattributes`, MIT license.
- CMake: static library `MoonEngine` + `Sandbox` app, presets for Debug / Release / Dist, precompiled header.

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

---

## 2026-12-12 (Sat) – A safety net

- **Warnings as errors** (`/W4 /WX`, `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion … -Werror`),
  applied per target with `moon_set_warnings()` so third-party code is not affected.
- **AddressSanitizer** as a CMake option and `x64-debug-asan` preset. A deliberate `arr[4]` on a 4-element array
  was reported as heap-buffer-overflow at the exact line.
- **clang-format** (Allman braces, 4 spaces, 120 columns) and **clang-tidy** (bugprone, performance, modernize,
  naming rules), plus an `x64-debug-tidy` preset that runs clang-tidy on every build.

### Lessons learned
- **No spaces in project paths.** `C:\VS Projects` broke the PCH flags for clang-tidy. Moved the repo.
- **clang-tidy reads the file from disk**, not from the editor. Save first, then analyze.
- clang-tidy can't analyze with a PCH from another compiler, so the tidy preset turns the PCH off.

## 2026-12-13 (Sun) – Tests, CI and an architecture decision

- **doctest**, with every `TEST_CASE` visible in the Test Explorer via `doctest_discover_tests`.
- **GitHub Actions** with 6 jobs: Windows Debug/Dist, Linux GCC, Clang, Clang + ASan/UBSan, Clang + clang-tidy.
  Green on the first run, badge in the README.
- **Decision:** stay with OpenGL 4.6, but shape the renderer like Vulkan (an RHI layer: pipeline state objects,
  buffers via descriptors and handles, no GL types in public headers). A Vulkan backend is an idea for year two.

## 2026-12-14 – 2026-12-15 – Core.h and asserts

- `Core.h`: `u8 … u64`, `f32/f64`, `usize/isize` with `static_assert`s, platform and compiler detection,
  `MOON_FORCE_INLINE`, `MOON_BIT`, `MOON_API`, `MOON_DEBUG_BREAK`.
- Assert system: `MOON_ASSERT`, `MOON_VERIFY` (expression still runs in Dist) and `MOON_ENSURE` (non-fatal).

### Lessons learned
- **Check `__clang__` before `_MSC_VER`**: clang-cl defines both.
- **`__linux__` is lowercase.** `__LINUX__` silently matches nothing.
- **`do { … } while (0)`** makes a multi-line macro behave like a single statement.
- **`(void)sizeof(cond)`** keeps variables "used" when asserts are compiled out, so Dist builds don't fail on
  unused variables.
- The Linux CI found things MSVC never complained about, including a clang-tidy check (`modernize-macro-to-enum`)
  that doesn't understand preprocessor feature macros.

## 2026-12-15 – 2026-12-19 – The math library (twice)

- The first version was based on code from another engine (Cell): unions with anonymous structs for swizzles.
  GCC and Clang rejected it under `-Wpedantic`, plus `-Wshadow`, `-Wtype-limits` and `-Wsign-conversion` errors.
- Then I noticed Cell is licensed **CC BY-NC 4.0**, which doesn't fit an MIT repo. So the math library was
  rewritten from scratch:
  - `Vec2/3/4` with plain members, `explicit` single-value constructors, swizzles as functions (`v.xy()`)
  - all operators written once for every size, `dot`, `cross`, `length`, `normalize`, `lerp`
  - `Mat2/3/4`, column-major like OpenGL, with `fromRows` / `fromColumns`
  - right-handed coordinate system: +X right, +Y up, forward is -Z

### Lessons learned
- **Look at the LICENSE before copying code.** Ideas are free, code isn't.
- **Templates are only fully checked when they are used.** Errors showed up the first time a function was called,
  which is a good reason to test every function at least once.
- `std::type_identity_t<T>` lets `v * 2` work for a `Vec3f` without accepting any type as a "scalar".
- GCC is the strictest of the three compilers. WSL with Ubuntu gives me the same GCC as the CI locally.

## 2026-12-18 – README and logo

- README tagline: *"One developer, one year, one engine. Built commit by commit, mistakes included."*
- Logo: a moon inside a gear, with smoke rising from it (moonshine as in the distillery).

## 2026-12-18 – 2026-12-19 – Logging

- Levels TRACE to FATAL, categories (CORE, PLATFORM, RENDER, AUDIO, PHYSICS, GAME), time since start,
  aligned columns.
- Colors via ANSI codes, but only when the output is a terminal (on Windows after enabling virtual terminal mode).
- Macros `MOON_LOG_INFO(RENDER, "Loaded {} meshes", n)` with `std::format` syntax: a wrong number of arguments is
  a compile error, and filtered messages are never formatted. FATAL always gets through, breaks and aborts.

### Lessons learned
- A static member needs a definition like `Type Class::s_member;` in the `.cpp`. Without `Class::` it's a new
  global variable with the same name.
- MSVC doesn't warn about a missing `case` in a `switch` over an enum. GCC and Clang do.
- doctest + MSVC + `std::string_view` comparisons need `DOCTEST_CONFIG_USE_STD_HEADERS`.

## 2026-12-25 – 2026-12-31 – Lifecycle and the first window

- Skipped the log sinks card for now. The logger still needs a mutex before the job system arrives.
- `Application` base class (`onInit`, `onUpdate`, `onShutdown`) and `Engine::run`: init, main loop with
  `deltaTime`, shutdown in reverse order. A test checks that each step runs the right number of times.
- **A GLFW window**, hidden behind the engine's own `Window` interface in a separate `MoonPlatform` target.
  No engine code ever includes a GLFW header.
- Re-planned the next weeks: a "first pixels" sprint (window → OpenGL context → debug output → shader class →
  buffers → first triangle) now comes before the memory allocators. Seeing something on screen early matters.

## Review of the last three weeks

**Went well:** I'm more than a week ahead of the plan. The tooling (warnings, sanitizers, clang-tidy, CI) caught a
lot of real problems before they became bugs.

**Too much:** The day with macro tricks (`##`, `__VA_ARGS__`) and the Windows console API at the same time was
over my head.

**Next up:** OpenGL 4.6 context with glad.
