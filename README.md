# hfim-template-nezha-c906

A ready-to-run HFIM setup for the Allwinner Nezha C906: RISC-V RV64,
single core, on QEMU. This is the stable, most-exercised platform in the
framework, and the right place to start.

**Fork this repository** (or use it as a GitHub template) to begin a
campaign repository of your own. Nothing here is a dependency: the fork is
yours to version, and the simulator and the tool are pinned by name and
version in `hfim.yaml`, not vendored.

## Ten minutes from clone to first campaign

    pipx install git+ssh://git@github.com/HI-REST/hfim-core@v1.2.1
    git clone git@github.com:HI-REST/hfim-sim-qemu.git && (cd hfim-sim-qemu && ./build.sh)
    git clone git@github.com:HI-REST/hfim-sdk.git
    hfim doctor            # says what is missing, if anything

    ../hfim-sdk/build.sh benchmarks/fibonacci

The build step compiles `main.c` against the injection contract and
links it with the boot code in `startup/riscv64/`, leaving an ELF under
`benchmarks/fibonacci/build/`. Everything after that works on the ELF.

That needs a RISC-V cross compiler, which the `hfim-sim-qemu` image
already carries. On a machine without one on `PATH`, run the build step
inside it instead:

    docker run --rm -v "$PWD/..:/w" hfim-sim-qemu:9.2.2 \
      bash -c 'cd /w/my-campaigns && /w/hfim-sdk/build.sh benchmarks/fibonacci'

    hfim golden fibonacci --config campaigns/fibonacci-register.yaml
    hfim run campaigns/fibonacci-register.yaml

The golden run is the reference: the same benchmark with no fault, whose
output every injected run is compared against. Then ten single-bit flips
land in the integer registers, and `results/<campaign-id>/injections.csv`
tells you what each one did.

## What is in here

| Path | What it is |
|---|---|
| `hfim.yaml` | what this template is and what it pins: core range, simulator, board, startup |
| `board.yaml` | the C906 board description core reads |
| `startup/<arch>/` | the bare-metal boot for this board: `start.S` and the linker script |
| `modules/` | board drivers a benchmark can use: UART, clocks, C906 cache and CSR helpers |
| `benchmarks/fibonacci/` | one benchmark: `main.c` and its `fim.yaml` (what to observe) |
| `campaigns/` | one campaign: ten register flips, seed 7 |

## Adding your own benchmark

Copy `benchmarks/fibonacci` and edit two files. In `main.c`, call
`fim_init()` where the measured work begins and `fim_exit(0)` where it
ends; anything you want compared must be a file-scope `volatile` so it
survives to the end. In `fim.yaml`, name those variables and their types
under `observable_outputs`. Then point a campaign at it.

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
