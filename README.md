# tsumugi (WIP)

tsumugi is an IPC Stub Generator for applications based on the A9N Microkernel. It generates C, C++, and Rust code from tsumugi IDL.

## Build (Out-of-Source)

```sh
cmake -B build -G Ninja
ninja -C build
```

## Usage

```sh
./tsumugi <input.idl>
```
