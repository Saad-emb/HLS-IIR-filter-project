# 2nd Order IIR Filter (Vitis HLS Implementation)
This repository contains the C/C++ source code for a fully pipelined 2nd-order Infinite Impulse Response (IIR) filter, designed for hardware implementation using Vitis High-Level Synthesis (HLS).

## Architecture & Performance
- Filter Order: 2nd Order (defined by b0, b1, b2, a1, a2).

- Structure: Direct Form II Transposed (an efficient structure for parallel implementation).

- Throughput: Achieves an Initiation Interval (II) of 1 due to the #pragma HLS PIPELINE directive, allowing a new sample to be processed every clock cycle.

- State Management: Previous input and output samples are stored in static variables, which the HLS tool maps to dedicated Flip-Flops (FFs) in the hardware.

## Data Type and Scaling
The filter is designed to use integer arithmetic (DATA_TYPE is defined as int) to simulate fixed-point behavior, which is ideal for FPGA resource utilization.

- Data Type: int (defined in iir.h).

- Scaling: All fractional coefficients and input data are scaled by a factor (e.g., SCALE = 1000) in the C/C++ code.

- Output: The iir function outputs the raw, unscaled accumulated result. The scaling division (/ SCALE) must be handled either in the testbench (for simulation verification) or by downstream hardware logic.

Files
| File       | Description                                                                                                                                                                                                                                                                           |
|-------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| **iir.h**       | Defines the `DATA_TYPE` and declares the `iir` function prototype.                                                                                                                                                                                                                  |
| **iir.cpp**     | Core HLS function. Contains the 2nd-order filter equation and state management logic, along with HLS pragmas (`PIPELINE`, `ap_ctrl_none`).                                                                                                   |
| **iir_tb.h**    | Header for the testbench.                                                                                                                                                                                                                                                          |
| **iir_tb.cpp**  | Testbench. Contains the golden reference model (`iir_golden`), test vectors, coefficient definitions (scaled by `SCALE`), and verification logic. Ensures cycle-accurate comparison with the hardware function.                              |


## Usage in Vitis HLS
Create a new HLS project targeting the iir function as the top-level function.

- Add iir.cpp and iir.h as source files.

- Add iir_tb.cpp and iir_tb.h as testbench files.

- Run C Simulation (csim) to verify functional correctness.

- Run C Synthesis (csynth) to generate RTL and view resource utilization.
