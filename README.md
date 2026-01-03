# CPP command-line arguments

A single-header argument parser, writen in C++ made for simple use and automatic generation of necessary code.

## Features

- **Single header file:** You just need to include a `cmd_args.hpp` file and you are good to go,
- **No boilerplate code:** Use options defined as macros and get code ready to use,
- **Type-safe:** Supports common C++ types,
- **Flexible:** Handle required arguments, optional arguments with defaults, and boolean flags in any combination,
- **User-friendly:** Arguments can be typed in short and/or long versions, including short-cuts,
- **Automatic help generation:** Professional-looking usage and help text generated from your definitions

## Quick Start

### 1. Define your arguments

```cpp
// Define required arguments
#define REQUIRED_ARGS \
    REQUIRED_STRING_ARG(report_name, "-r", "--report", "report", "Report name") \
    REQUIRED_UINT_ARG(records_wanted, "-w", "--wanted", "records", "How much records to print")

// Define optional arguments with defaults
#define OPTIONAL_ARGS \
    OPTIONAL_FLOAT_ARG(gray, 50.0, "-g", "", "gray", "Amount of gray to use")

// Define boolean flags
#define BOOLEAN_ARGS \
    BOOLEAN_T_ARG(help, "-h", "--help", "Show help")
```

### 2. Include CppCmdArgs

```cpp
#include "cmd_args.h"
```

### 3. Use it in your main function

```cpp
#include<vector>
#include<string>
#include<print>

int main(int argc, char* argv[]) {
    // Initialize with the default values specified above
    auto args = cmd_args::init_args();
    std::vector<std::string> errors;

    // Parse arguments
    if( !cmd_args::parse(argc, argv, args, errors) || args.help ) {
        if( !errors.empty() ) {
            for( auto& err : errors ) {
                std::print("{}\n", err);
            }
        }
        cmd_args::print_help(argv[0]);
        return 1;
    }

    // Use your arguments
    std::print("Generating '{}' with {} records\n", args.report_name, args.records_wanted);
    std::print("Will use {}% of black ink\n", args.gray);

    return 0;
}
```

### 4. Compile and Run

```bash
gcc report_generator.cpp -o report_generator
./report_generator --report "Annular report" -w50 -g 40.0
```

## Argument Types

### Required Arguments

Required arguments must be provided by the user:

```cpp
#define REQUIRED_ARGS \
    REQUIRED_<type>_ARG(name, flag or "", long_arg or "", "label", "description") \
    (...)
```

**Supported types:**
- `REQUIRED_STRING_ARG` - `std::string`
- `REQUIRED_CHAR_ARG` - `char`
- `REQUIRED_INT_ARG` - `int`
- `REQUIRED_UINT_ARG` - `unsigned int`
- `REQUIRED_LONG_ARG` - `long`
- `REQUIRED_ULONG_ARG` - `unsigned long`
- `REQUIRED_LLONG_ARG` - `long long`
- `REQUIRED_ULLONG_ARG` - `unsigned long long`
- `REQUIRED_SIZE_ARG` - `size_t`
- `REQUIRED_FLOAT_ARG` - `float`
- `REQUIRED_DOUBLE_ARG` - `double`

### Optional Arguments

Optional arguments may has been omitted by the user and has got default values:

```cpp
#define OPTIONAL_ARGS \
    OPTIONAL_<type>_ARG(name, default_value, flag or "", long_arg or "", "label", "description")
```

**Supported types:** Same as required arguments, but with `OPTIONAL_` prefix.

### Boolean Arguments

Boolean flags sets its values to `true` or `false` when selected by the user:

```cpp
#define BOOLEAN_ARGS \
    BOOLEAN_T_ARG(true_setter, flag or "", long_arg or "", "description") \
    BOOLEAN_F_ARG(false_setter, flag or "", long_arg or "", "description")
```

Optionally there is also `BOOLEAN_MANY_ARG(name, flag, long_arg, description)` that allow
a boolean flag to be set more than once. The value of `args.name` will be then of `unsigned int` type.

## Advanced Usage

### Short and long flags

In each argument declaration:
- `flag` can be set to a short name like `"-f"` or turned off completely by declaring it as `""`,
- `long_arg` can be set to a long name like `"--set-flag"` or turned off completely by declaring it as `""`

### Error Handling

`cmd_args::parse(...)` returns `false` if parsing fails (e.g., not enough required arguments).
Any errors are collected in a `std::vector<std::string>` object passed as the last argument.

```cpp
if( !cmd_args::parse(argc, argv, args, errors) ) {
    std::cerr "Error parsing arguments" << std::endl;
    for( auto& err : errors ) {
        std::cerr << err << std::endl;
    }
    cmd_args::print_help(argv[0]);
    return 1;
}
```

## Installation

1. Download `cmd_args.hpp`
2. Place it in your project directory or include path
3. Include it in one of your source files: `#include "cmd_args.hpp"`

No compilation or linking required &mdash; it's header-only!
