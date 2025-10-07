#include "iir.h"

/**
 * @brief Implements a 2nd-order Infinite Impulse Response (IIR) filter.
 * * This function calculates the current output sample y[n] based on the current
 * input x[n] and the four previous states (x[n-1], x[n-2], y[n-1], y[n-2]).
 * * The implementation uses the Direct Form II Transposed structure which is
 * generally better for pipelining in HLS.
 * * @param x The current input sample x[n].
 * @param y The calculated output sample y[n].
 */
void iir(DATA_TYPE x, DATA_TYPE &y){
// HLS Pragmas for Interface Control:
// ap_ctrl_none specifies no control signals (ap_start, ap_done, etc.)
// are generated, treating the function as an always-running block.
#pragma HLS INTERFACE ap_ctrl_none port=x
#pragma HLS INTERFACE ap_ctrl_none port=y
#pragma HLS INTERFACE ap_ctrl_none port=return

// PIPELINE pragma ensures an Initiation Interval (II) of 1,
// allowing a new sample to be processed every clock cycle.
#pragma HLS PIPELINE

	// Static state variables infer dedicated Flip-Flops (Registers) in hardware.
	static DATA_TYPE xn1 = 0; // x[n-1] delay element
	static DATA_TYPE xn2 = 0; // x[n-2] delay element

	static DATA_TYPE yn1 = 0; // y[n-1] delay element (feedback)
	static DATA_TYPE yn2 = 0; // y[n-2] delay element (feedback)

	DATA_TYPE xn = x; // Assign current input to x[n]
	DATA_TYPE yn;     // Local variable for current output y[n]

    // Core filter equation calculation:
    // y[n] = b0*x[n] + b1*x[n-1] + b2*x[n-2] - a1*y[n-1] - a2*y[n-2]
    // Note: The result is UNCALED (must be divided by SCALE in the testbench/next stage).
	yn = b0*xn + b1*xn1 + b2*xn2 - a1*yn1 - a2*yn2;

    // Shift registers for input states:
	xn2 = xn1;
	xn1 = xn;

    // Shift registers for output states (feedback path):
	yn2 = yn1;
	yn1 = yn;

	// Assign the calculated result to the output reference
	y = yn;
}
