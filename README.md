# Binary Solidification in SYCL

A 2D phase-field simulation of a solid seed growing into its melt in a binary
alloy, written in C++ with SYCL and compiled with Intel's `icpx`.

It uses the Kim-Kim-Suzuki (KKS) model, with cubic interface anisotropy, an
anti-trapping current and a temperature field with latent heat. The free
energies in use are for aluminium-silicon (Al-Si).

![Phase field and concentrations at the end of the default run](docs/images/final_state.png)

*End of the default run on a 260 x 260 mesh: phase field φ (1 = solid,
0 = liquid), overall concentration X₁, and the concentrations X_l and X_s of the
liquid and solid phases. Axes are grid points.*

## Requirements

- Linux
- [Intel oneAPI](https://www.intel.com/content/www/us/en/developer/tools/oneapi/overview.html)
  with the DPC++/C++ compiler (`icpx`) and oneDPL
- Python 3 with `numpy`, `pandas`, `matplotlib` and Jupyter, to view the results

## Build and run

```bash
./run.sh          # 2D, 260 x 260 mesh
./run.sh 2 400    # 2D, 400 x 400 mesh
```

The script loads oneAPI from `/opt/intel/oneapi/setvars.sh` if `icpx` is not
already available. If yours is somewhere else:

```bash
ONEAPI_SETVARS=/path/to/setvars.sh ./run.sh
```

To compile by hand from the repository root:

```bash
source /opt/intel/oneapi/setvars.sh
icpx -fsycl -DSYS_DIM=2 -DMESHSIZE=260 src/main.cpp -o main
mkdir -p out
./main
```

Run `main` from the repository root, because it writes to `./out`. If that
folder does not exist, no files are written and no error is shown.

> `run.sh` deletes the CSV files of the previous run from `out/`. Copy them
> somewhere else first if you want to keep them.

## Output

Files are named `out/<field>_<RUN_ID><iteration>.csv`, for example
`out/ph_SMALL_200.csv`. Each file holds the whole mesh, one row per line, with
no header.

| Prefix | Field |
|--------|-------|
| `ph_`  | phase field φ (1 = solid, 0 = liquid) |
| `x1_`  | overall solute concentration |
| `xl_`  | solute concentration of the liquid phase |
| `xs_`  | solute concentration of the solid phase |
| `T_`   | temperature (K) |

- Iteration `0` is the initial state. `T_` is not written for it.
- Iteration `1` is the **final** state, not the first iteration.
- The rest are written every `SAVE_FREQUENCY` iterations.

The default run writes 59 files, about 50 MB. `out/` is ignored by git.

To plot the results, open `notebooks/view_results.ipynb`.

## Settings

Everything except the mesh size is set in `src/global_variables.h`. Recompile
after changing it.

| Name | Default | Meaning |
|------|---------|---------|
| `RUN_ID` | `SMALL_` | text added to the output file names |
| `ITERATIONS` | 2000 | iterations; each one does **two** time steps |
| `SAVE_FREQUENCY` | 200 | iterations between saved files |
| `DX`, `DT` | 0.066, 1e-4 | grid spacing and time step |
| `EE` | 0.093 | gradient energy coefficient ε₀ |
| `W` | 100 | height of the double-well barrier |
| `DIFFUSIVITY_LIQ`, `DIFFUSIVITY_SOL` | 1.0, 0.1 | solute diffusivities |
| `THERMAL_DIFFUSIVITY` | 1.2 | thermal diffusivity |
| `LATENT_HEAT_SLD` | 10 | latent heat term in the temperature equation |
| `TEMP_SOLID`, `TEMP_LIQ` | 923.6, 928.6 | initial temperature of seed and melt (K) |
| `INIT_X1s`, `INIT_X1l` | 0.18, 0.10 | initial concentration of seed and melt |
| `GUESS_X1s`, `GUESS_X1l` | 0.022, 0.055 | starting guess for the phase concentrations |

`EPS4` is defined there too, but nothing uses it.

The seed is a circle at the centre of the mesh, with a radius of one eighth of
the mesh size (`lib/init.h`).

## Repository layout

```
├── run.sh                    compile and run
├── src/
│   ├── main.cpp              setup, time loop and output
│   ├── global_variables.h    all settings
│   ├── GE_solvers.h          Newton solver for the phase concentrations
│   ├── KKS.h                 kernel declarations
│   └── KKS2D.cpp             phase, temperature and concentration kernels
├── lib/
│   ├── init.h                initial conditions
│   ├── operators.h           gradient, Laplacian, anisotropy
│   ├── iterate.h             submits the kernels for one time step
│   └── io.h                  CSV/VTK writers and the start-up printout
├── gibbs/
│   ├── G_v4.h                Al-Si free energies (the ones in use)
│   └── unused/               earlier fits and generated TDB functions
├── notebooks/
│   ├── view_results.ipynb    plots the output
│   ├── anisotropy_check.ipynb  tests the anisotropy function on a circle
│   ├── GE_analysis.ipynb     Al-Si free-energy curves (SageMath)
│   └── GES_int_sage.ipynb    loads tabulated free energies (data not included)
└── docs/
    ├── theory.md             model equations
    └── code.md               how the code works, and known issues
```

## Limitations

- Only 2D works. `SYS_DIM=3` does not compile.
- The program always runs on the CPU (`cpu_selector_v` in `src/main.cpp`).
- The code differs from the written model in several places. Read
  [Known issues](docs/code.md#known-issues) before using the results
  quantitatively.

## Documentation

- [Model equations](docs/theory.md)
- [How the code works](docs/code.md)
