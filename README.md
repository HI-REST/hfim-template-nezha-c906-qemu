# hfim-template-nezha-c906

A ready-to-run HFIM setup for the Allwinner Nezha C906: RISC-V RV64,
single core, on QEMU. It runs on `hfim-sim-qemu-xuantie`, the XuanTie fork
of QEMU, which has the real C906 CPU models; the board asks for `c906fdv`
(the C906 with FPU and vector unit). This is the stable, most-exercised
platform in the framework, and the right place to begin.

Before this template was named `hfim-template-nezha-c906-qemu` it ran on
upstream QEMU with a generic `rv64` CPU. Results from those runs are
`rv64` results; do not mix them with `c906fdv` ones.

**Fork this repository** (or use it as a GitHub template) to begin a
campaign repository of your own. Nothing here is a dependency: the fork is
yours to version, and the simulator and the tool are pinned by name and
version in `hfim.yaml`, not vendored.

## Ten minutes from clone to first campaign

Install the tool, a simulator and the SDK first:
[Install](https://github.com/HI-REST/hfim-docs/blob/main/docs/start-here/install.md)
covers all three, and names the version to use. `hfim doctor` says what
is still missing.

Then, from this directory:

    ../hfim-sdk/build.sh benchmarks/fibonacci

The build step compiles `main.c` against the injection contract and
links it with the boot code in `startup/riscv64/`, leaving an ELF under
`benchmarks/fibonacci/build/`. Everything after that works on the ELF.

That needs XuanTie's bare-metal compiler (`riscv64-unknown-elf-gcc`,
XuanTie elf-newlib V3.0.1), which the `hfim-sim-qemu-xuantie` image
carries. `hfim run` builds inside that image on its own. XuanTie publishes
the compiler for x86-64 only, so on an Apple Silicon Mac the image cannot
run it yet.

    hfim run campaigns/fibonacci/register.yaml

`hfim run` measures the golden run first: the same benchmark with no
fault, whose output every injected run is compared against. Then ten
single-bit flips land in the integer registers, and
`results/<campaign-id>/injections.csv` tells you what each one did.
`campaigns/fibonacci/memory.yaml` flips bits in the benchmark's data
instead.

## What is in here

| Path | What it is |
|---|---|
| `hfim.yaml` | what this template is and what it pins: core range, simulator, board, startup |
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
`benchmark:` and name those variables and their types under
`observable_outputs`, and the two campaigns beside it include it.

The type matters: `uint64_t[64]` is compared element by element, so a
report can say which index diverged, not just that something did.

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

`hfim-template-polarfire-zephyr` for the PolarFire U54 with Zephyr, and
the gem5 templates for cache, coherence and NVM work.
