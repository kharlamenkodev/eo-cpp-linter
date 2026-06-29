# EO C++ Linter

Out-of-tree `clang-tidy` checks for a practical subset of Elegant Objects rules.
The checks intentionally use conservative AST heuristics suitable for CI. Rules
that require subjective design judgment are documented but not diagnosed.

## Build

The project is pinned to LLVM 18. The included dev container installs the needed
Clang, LLVM, clang-tidy, and lit tooling.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the checks against a compilation database:

```bash
clang-tidy --load ./build/lib/EoTidyModule.so -p build path/to/file.cpp
```

Some platforms emit the module as `libEoTidyModule.so`; either path is fine as
long as it points to the built shared object.

## Release Container

The production image is separate from the dev container. It contains
`clang-tidy-18`, the compiled EO module, and a small entrypoint that loads the
module automatically.

Build the image locally:

```bash
docker build -t eo-cpp-linter:local -f docker/release.Dockerfile .
```

Run it against a project with a compilation database:

```bash
docker run --rm \
  -v "$PWD:/src" \
  -w /src \
  eo-cpp-linter:local \
  -p build src/foo.cpp
```

If no `--checks` or `-checks` option is provided, the entrypoint defaults to
`-*,eo-*`. You can override that per invocation:

```bash
docker run --rm \
  -v "$PWD:/src" \
  -w /src \
  eo-cpp-linter:local \
  --checks='-*,eo-final-or-abstract' src/foo.cpp -- -std=c++20
```

Recommended Docker Hub tags:

- `yourdockerhub/eo-cpp-linter:0.1.0`: immutable release.
- `yourdockerhub/eo-cpp-linter:0.1`: latest patch for a minor line.
- `yourdockerhub/eo-cpp-linter:llvm18`: latest image on the LLVM 18 line.
- `yourdockerhub/eo-cpp-linter:latest`: convenience tag for manual use.

Prefer immutable version tags in CI.

Publishing is handled by `.github/workflows/docker-release.yml` on tags such as
`v0.1.0`. Configure these repository secrets before publishing:

- `DOCKERHUB_USERNAME`
- `DOCKERHUB_TOKEN`

## clang-tidy Configuration

The repository `.clang-tidy` enables all checks:

```yaml
Checks: '-*,eo-*'
```

Common options:

- `IgnoredClassRegex`: suppresses a check for matching class names.
- `IgnoredMethodRegex`: suppresses a check for matching method names.
- `eo-no-getters-setters.TreatIsAsGetter`: also treat `is*` methods as getters.
- `eo-name-is-not-job-title.ForbiddenSuffixes`: comma-separated suffix list.

## Checks

### `eo-no-getters-setters`

EO principle: objects should not expose themselves as passive data holders.

C++ signal: public non-static methods named `get*`, `set*`, optionally `is*`,
and public mutating methods with parameters that assign to object fields.

Rejected:

```cpp
class Price final {
public:
  int getCents() const;
  void setCents(int cents) { cents_ = cents; }
private:
  int cents_;
};
```

Accepted:

```cpp
class Price final {
public:
  int plusTax() const;
private:
  const int cents_;
};
```

Known false positives: compatibility APIs and DTO boundaries. Suppress with
`IgnoredClassRegex`, `IgnoredMethodRegex`, or a local `NOLINT`.

### `eo-no-static-behavior`

EO principle: behavior should live in objects and collaborators, not utility
procedures.

C++ signal: public static methods and classes that contain public static methods
without instance state or behavior.

Static constants, aliases, and enum-like type containers are not reported unless
they also expose public static methods.

### `eo-immutable-object`

EO principle: immutable objects are easier to reason about and compose.

C++ signal: private non-const fields, plus public non-const methods that assign
to fields of `this`.

Known false positives: caches, lazy initialization, and wrappers around mutable
system resources. Prefer explicit suppression at those sites.

### `eo-final-or-abstract`

EO principle: inheritance should be deliberate. A type is either an interface or
a closed implementation.

C++ signal: concrete class or struct definitions that are neither `final` nor
abstract.

### `eo-contracts`

EO principle: public behavior should enter concrete objects through contracts.

C++ signal: public methods on concrete classes that do not override an inherited
method. Constructors, destructors, conversions, overloaded operators, deleted
methods, and static methods are ignored.

### `eo-name-is-not-job-title`

EO principle: object names should say what the object is, not describe a job.

C++ signal: class names ending in configured suffixes such as `Manager`,
`Service`, `Controller`, `Factory`, `Helper`, `Utils`, `er`, or `or`.

## Design Guidance Not Diagnosed

The linter does not try to decide whether a type represents a real-world entity,
whether its abstraction is philosophically pure, or whether a decoration chain is
semantically correct. Those ideas are useful review guidance, but they are not
stable syntax-level diagnostics.
