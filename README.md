# hfim-template-nezha-c906-qemu

A ready-to-run HFIM setup for the Allwinner Nezha C906: RISC-V RV64,
single core, on QEMU. It runs on `hfim-sim-qemu-xuantie`, the XuanTie fork
of QEMU, which has the real C906 CPU models; the board asks for `c906fdv`
(the C906 with FPU and vector unit). This is the stable, most-exercised
platform in the framework, and the right place to begin.

Before this template was named `hfim-template-nezha-c906-qemu` it ran on
upstream QEMU with a generic `rv64` CPU. Results from those runs are
`rv64` results; do not mix them with `c906fdv` ones.

Start a campaign repository of your own from it with `hfim init`, which
copies this template into a new git repository. The copy is yours to
version; the tool, the simulator and the SDK are pinned by name and version
in `hfim.yaml`, not vendored, and `hfim template update` brings in this
template's later fixes.

## From install to first campaign

Install hfim first: [Install](https://github.com/HI-REST/hfim-docs#install)
names the version to use. Then:

    hfim init nezha-c906-qemu my-campaigns
    cd my-campaigns
    hfim setup
    hfim run campaigns/fibonacci/register.yaml

`hfim setup` installs what `hfim.yaml` pins, `hfim-sim-qemu-xuantie` and
`hfim-sdk`, into `~/.hfim`, and `hfim doctor` says what is still missing.

`hfim run` builds the benchmark first: it compiles `main.c` against the
injection contract and links it with the boot code in `startup/riscv64/`,
with XuanTie's bare-metal compiler (`riscv64-unknown-elf-gcc`, elf-newlib
V3.0.1) inside the `hfim-sim-qemu-xuantie` image, and leaves the ELF under
`benchmarks/fibonacci/build/`. `hfim build benchmarks/fibonacci` builds it
alone. XuanTie publishes that compiler for x86-64 Linux only, so the image
is `linux/amd64` on every machine (from `hfim-sim-qemu-xuantie` 9.0.2): an
Apple Silicon Mac runs it emulated, slower, and builds the same ELF as an
x86-64 machine. A server runs it too, with `hfim run --on <server>
campaigns/fibonacci/register.yaml`.

Then `hfim run` measures the golden run: the same benchmark with no
fault, whose output every injected run is compared against. Then ten
single-bit flips land in the integer registers, and
`results/<campaign-id>/injections.csv` tells you what each one did.
`campaigns/fibonacci/memory.yaml` flips bits in the benchmark's data
instead.

## What is in here

| Path | What it is |
|---|---|
| `hfim.yaml` | what this template is and what it pins: core range, simulator, SDK, board, startup |
| `board.yaml` | the C906 board description core reads |
| `startup/<arch>/` | the bare-metal boot for this board: `start.S` and the linker script |
| `modules/` | board drivers a benchmark can use: UART, clocks, C906 cache and CSR helpers |
| `benchmarks/fibonacci/` | one benchmark: its code, `main.c`, and nothing else |
| `campaigns/fibonacci/fibonacci.yaml` | what every campaign of fibonacci shares: the benchmark and what to observe |
| `campaigns/fibonacci/register.yaml` | a campaign: ten register flips, seed 7; it includes `fibonacci.yaml` |
| `campaigns/fibonacci/memory.yaml` | a campaign: twenty flips in `result[]`; it includes `fibonacci.yaml` |

A campaign file names the files it shares settings with under `include:`,
by paths relative to itself. The file you run wins: an included file only
fills what the campaign leaves unset, and among the files of one
`include:` list the first one listed wins.

## Adding your own benchmark

Copy `benchmarks/fibonacci` and edit `main.c`: call `fim_init()` where
the measured work begins and `fim_exit(0)` where it ends; anything you
want compared must be a file-scope `volatile` so it survives to the end.
A benchmark directory holds code only. Then copy `campaigns/fibonacci/`
too: in its `fibonacci.yaml` (renamed after your benchmark), set
`benchmark:` and name those variables under `observable_outputs`, and the
two campaigns beside it include it.

Each variable's type and size come from the ELF: `uint64_t result[64]` is
compared element by element, so a report can say which index diverged, not
just that something did. Declare `type:` only when the toolchain gets it
wrong.

## Results

The small tier of a campaign is committed with your fork: `injections.csv`,
the faultlist, metadata, provenance, the report. That is what makes a run
readable and comparable months later.

The per-injection tree (state dumps, simulator logs) is large and stays
out of git. Send it to a store and the manifest records where:

    hfim results --store ssh://user@host/srv/fim/archive push <campaign-id> results/<campaign-id>
    hfim results --store ssh://user@host/srv/fim/archive fetch <campaign-id> ./restored

Set `results_store:` in `hfim.yaml` and the `--store` flag becomes optional.

## Other templates

`hfim-template-polarfire-zephyr-qemu` for the PolarFire U54 with Zephyr,
and, from hfim-core 1.15, `hfim-template-nezha-c906-gem5` for this same
C906 on gem5: its caches, coherence between two harts, and non-volatile
memory.
