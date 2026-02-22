# Changelog

All notable changes to this project will be documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.0] - 2026-02-22

### Added
- Initial release.
- Header-only integer expression evaluator (`TinyExpr.hpp`).
- Support for arithmetic, bitwise, shift, relational, equality, logical, and ternary operators.
- Short-circuit evaluation for `&&` and `||`.
- Variable support via `std::map`.
- Hexadecimal literals (`0x` prefix).
- Predefined specializations: `TinyExpr` (64-bit), `TinyExpr32`, `TinyExpr16`, `TinyExpr8`.
- Template base `TinyExprT<T>` for custom integral types.
- Version macros: `TINYEXPR_VERSION`, `TINYEXPR_VERSION_MAJOR/MINOR/PATCH`.
