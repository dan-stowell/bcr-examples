# Protobuf 32.1 Bazel Module Example

This example demonstrates how to use the protobuf rules from the Bazel Central Registry (BCR).

## Overview

This example showcases:

- Basic protobuf message definitions with nested messages and enums
- Advanced protobuf features using well-known types (Timestamp, Duration, Any)
- Integration with different language bindings (C++, Java, Python)
- Service definitions for gRPC
- Serialization and deserialization in C++

## Files

- `MODULE.bazel` - Bazel module definition that depends on protobuf
- `BUILD.bazel` - Build targets for proto libraries and C++ binary
- `example.proto` - Basic protobuf definitions (Person, AddressBook)
- `advanced_example.proto` - Advanced protobuf with well-known types and services
- `example_client.cc` - C++ example demonstrating protobuf usage

## Building and Running

### Prerequisites

- Bazel 7.0+ with bzlmod enabled

### Build all targets

```bash
bazel build //...
```

### Run the C++ example

```bash
bazel run //:example_client
```

### Build specific language bindings

```bash
# Build C++ protobuf libraries
bazel build //:example_cc_proto //:advanced_example_cc_proto

# Build Java protobuf libraries
bazel build //:example_java_proto

# Build Python protobuf libraries
bazel build //:example_py_proto
```

## Key Features Demonstrated

### 1. Basic Protobuf Rules

The `proto_library` rule defines the core protobuf schema:

```bzl
proto_library(
    name = "example_proto",
    srcs = ["example.proto"],
)
```

### 2. Language-Specific Bindings

Generate language-specific code using specialized rules:

```bzl
cc_proto_library(
    name = "example_cc_proto",
    deps = [":example_proto"],
)

java_proto_library(
    name = "example_java_proto",
    deps = [":example_proto"],
)

py_proto_library(
    name = "example_py_proto",
    deps = [":example_proto"],
)
```

### 3. Well-Known Types

Use Google's well-known types by depending on them:

```bzl
proto_library(
    name = "advanced_example_proto",
    srcs = ["advanced_example.proto"],
    deps = [
        "@protobuf//:timestamp_proto",
        "@protobuf//:duration_proto",
        "@protobuf//:any_proto",
    ],
)
```

### 4. C++ Integration

Link against the protobuf runtime in C++ binaries:

```bzl
cc_binary(
    name = "example_client",
    srcs = ["example_client.cc"],
    deps = [
        ":example_cc_proto",
        ":advanced_example_cc_proto",
        "@protobuf//:protobuf",
    ],
)
```

## Available Protobuf Rules

This example uses the following rules from `@protobuf`:

- `proto_library` - Core protobuf schema definition
- `cc_proto_library` - C++ code generation
- `java_proto_library` - Java code generation
- `py_proto_library` - Python code generation

## Well-Known Types Available

The protobuf module provides access to Google's well-known types:

- `@protobuf//:any_proto` - google.protobuf.Any
- `@protobuf//:timestamp_proto` - google.protobuf.Timestamp
- `@protobuf//:duration_proto` - google.protobuf.Duration
- `@protobuf//:empty_proto` - google.protobuf.Empty
- `@protobuf//:struct_proto` - google.protobuf.Struct
- `@protobuf//:wrappers_proto` - google.protobuf.*Value wrappers
- `@protobuf//:field_mask_proto` - google.protobuf.FieldMask

## Module Dependencies

This example depends on:

- `protobuf` version 32.1 from BCR
- `rules_cc` for C++ compilation

The protobuf module itself brings in its own dependencies including abseil-cpp, rules_java, rules_python, and others as needed.