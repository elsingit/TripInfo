# Testing Guide

## WP6: Unit tests for weather and roadworks modules

Adds unit tests with QtTest for the weather and roadworks modules, so the parsing, filtering and toggle logic can be verified without running the app.

### How to test

Build the project first, then run the tests from the build directory (for example `TripInfo/build/<kit-name>`).

#### Run all tests

```bash
ctest --output-on-failure
```

#### Run a single test executable

Use `-v1` for per-function output:

```bash
./tests/tst_weatherapi -v1
./tests/tst_roadworks -v1
```

#### Run a single test function

Pass the function name after the executable, for example:

```bash
./tests/tst_weatherapi cancelRemovesOldAlert
```

#### Run from Qt Creator

Alternatively, select a test target (`tst_weatherapi` or `tst_roadworks`) in Qt Creator and press **Run**.

All tests pass locally.