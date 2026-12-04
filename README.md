# ravenode

An open-source Zephyr library that turns an affordable microcontroller into a
low-channel-count AES67/RAVENNA audio-over-IP node.

**Status:** early development, not usable yet.

## Layout

| Path | Contents |
| --- | --- |
| `core/` | Portable C: protocol logic with no OS calls, no heap, no blocking |
| `port/` | Zephyr and chip-specific glue (added in later milestones) |
| `samples/node_2x2/` | Reference firmware: 2 channels in, 2 channels out |
| `tests/` | Ztest suites, run with Twister on `native_sim` |
| `docs/` | Verification log and test reports |

## Getting started

Set up Zephyr by following its
[Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html),
but initialise the workspace from this repository so the pinned Zephyr version is used:

```shell
west init -m <this repo's URL> --mr main ravenode-ws
cd ravenode-ws
west update
west packages pip --install
west sdk install
```

Build the sample (target board: Nucleo-H743ZI2):

```shell
west build -b nucleo_h743zi ravenode/samples/node_2x2
west flash
```

Run the tests on your computer:

```shell
west twister -p native_sim -T ravenode/tests -T ravenode/samples
```

The core also builds without Zephyr:

```shell
cmake -S ravenode/core -B build-core && cmake --build build-core
```

## License

Apache-2.0, see [LICENSE](LICENSE).
