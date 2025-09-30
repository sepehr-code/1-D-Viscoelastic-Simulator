# 1-D Viscoelastic Simulator

A modular C program for simulating the stress response of viscoelastic materials under arbitrary 1-D strain histories using the generalized Maxwell model (Prony series).

## Features

- **Generalized Maxwell Model**: Multiple Maxwell branches with configurable parameters
- **Time Integration**: Exact exponential integration for each branch
- **Multiple Load Types**: Step, ramp, sinusoidal, and CSV-based strain histories
- **CSV I/O**: Input custom strain histories and output simulation results
- **DMA Analysis**: Compute storage (G′) and loss (G″) moduli from sine responses
- **INI Configuration**: Simple configuration file format
- **CLI Interface**: Command-line tool with subcommands

## Build

```bash
make
```

This produces the `visco` executable.

## Usage

### Run Simulation

```bash
./visco run --config examples/step.ini
```

### DMA Analysis

```bash
./visco dma --in out_sine.csv --freq 1.0 --settle 5
```

### Help

```bash
./visco help
```

## Configuration File Format

Example INI file:

```ini
[material]
E_inf = 2000
E = 6000, 3000, 1500
tau = 0.05, 0.5, 5.0

[time]
t_end = 10.0
dt = 0.001
write_branches = 0

[load]
type = sine
sine_amp = 0.005
sine_freq_hz = 1.0

[output]
csv = out_sine.csv
```

### Load Types

- **step**: `step_amp`, `step_t_start`
- **ramp**: `ramp_rate`
- **sine**: `sine_amp`, `sine_freq_hz`, `sine_phase`
- **csv**: `csv_file` (path to time-strain CSV)

## Examples

Three example configurations are provided in the `examples/` directory:

- `step.ini` - Step load relaxation test
- `ramp.ini` - Ramp loading
- `sine.ini` - Sinusoidal loading for DMA

## Output

The simulator outputs CSV files with columns:
- `t`: Time
- `eps`: Strain
- `sig`: Stress
- `sig_0`, `sig_1`, ... : Branch stresses (if `write_branches = 1`)

## Architecture

The codebase is organized into modules:

- **prony**: Material model data structures and validation
- **solver**: Time integration and state management
- **loads**: Strain history generators
- **io_csv**: CSV input/output
- **config**: INI file parser
- **analysis_dma**: Dynamic mechanical analysis
- **errors**: Error handling and logging

## Requirements

- C11 compiler (gcc, clang)
- Standard C library
- Math library (-lm)

## Performance

Target: ~10 million time steps/minute on consumer hardware with double precision accuracy.

## License

MIT (or specify your license)

## Future Extensions

- Stress-controlled creep solver
- Parameter identification from data
- Temperature shift factors (WLF/Arrhenius)