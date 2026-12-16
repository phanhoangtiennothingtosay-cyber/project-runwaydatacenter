# Contributing

## Working principles

- Keep changes focused and modular.
- Preserve the separation between portable simulation code and platform/rendering code.
- Do not add a dependency without documenting why it is needed.
- Add or update tests for behavior changes.
- Do not invent historical hardware specifications. Record sources and uncertainty.
- Avoid giant manager classes and unrelated multi-purpose files.

## Local checks

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

## Commit style

Use concise imperative messages, for example:

- `Add IPv6 address value type`
- `Implement server compatibility validation`
- `Document Android renderer evaluation`

## Architecture changes

When changing module ownership or public interfaces, update `docs/ARCHITECTURE.md` and include the reason in the pull request or commit description.
