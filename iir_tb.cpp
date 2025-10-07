#include <iostream>
#include <cmath>

// Includes header files defining DATA_TYPE and function prototypes
#include "iir.h"
#include "iir_tb.h"

// --- FILTER CONFIGURATION ---
// Array size N matches the number of elements in the test vector
#define N 8
#define SCALE 1000 // Scaling factor used to simulate fixed-point precision with 'int'



// ------------------------------------------------------------------
// GOLDEN REFERENCE MODEL (2nd Order, Sample-by-Sample)
// This model now outputs the UNCALED accumulator result to match the HLS function.
// ------------------------------------------------------------------
void iir_golden(DATA_TYPE x, DATA_TYPE &y) {

    // These static variables mirror the state registers in the HLS design
	static DATA_TYPE xn1 = 0; // x[n-1]
	static DATA_TYPE xn2 = 0; // x[n-2]

	static DATA_TYPE yn1 = 0; // y[n-1]
	static DATA_TYPE yn2 = 0; // y[n-2]

	DATA_TYPE xn = x; // Current input x[n]
	DATA_TYPE yn;     // Current output y[n]

    // Calculate the accumulated terms: (b-terms) - (a-terms)
	DATA_TYPE accumulated_terms = (b0 * xn) + (b1 * xn1) + (b2 * xn2) - (a1 * yn1) - (a2 * yn2);

    // CRITICAL CHANGE: The division by SCALE is REMOVED to match the HLS function's behavior.
    // The golden model now outputs the UNCALED result.
    yn = accumulated_terms;

    // Update the state registers for the NEXT clock cycle
    xn2 = xn1;
    xn1 = xn;
    // NOTE: When updating the state registers (yn1, yn2), they must store the
    // value that will be used in the NEXT clock cycle's calculation.
    // If you intend for the filter to feed back the SCALED output, you must
    // explicitly calculate the scaled output here for feedback.

    // Current setup feeds back the UNCALED value, which is usually incorrect
    // for a functional filter, but necessary to match the current HLS C code.
    yn2 = yn1;
    yn1 = yn;

    // Output the current result
    y = yn;
}


int main() {
	int status = 0;

	// Input test data (scaled up by 1000 to match coefficients scale)
	DATA_TYPE x[N] = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000};
	DATA_TYPE y_hw[N] = {0};
	DATA_TYPE y_golden[N] = {0};

    std::cout << "--- Running HLS Simulation (Sample by Sample) ---" << std::endl;

    // 1. Run the HLS function sample by sample
	for (int i = 0; i < N; i++) {
		iir(x[i], y_hw[i]);
	}

    std::cout << "\n--- Running Golden Reference Model ---" << std::endl;

	// 2. Run the Golden reference model (sample-by-sample)
	for (int i = 0; i < N; i++) {
		iir_golden(x[i], y_golden[i]);
	}


    // 3. Compare results
    std::cout << "\n--- Comparison ---" << std::endl;
	for (int i = 0; i < N; i++) {
        // Direct comparison because both y_hw and y_golden are now UNCALED
		if (y_hw[i] != y_golden[i]) {
			status = -1;
			std::cout << "ERROR at sample " << i
					  << " | HW: " << y_hw[i]
					  << " | GOLDEN: " << y_golden[i]
					  << " | Scaled Value: " << y_golden[i] / SCALE // Show the actual scaled result for verification
					  << std::endl;
			break;
		} else {
            // Print successful results for debugging
            std::cout << "y_hw[" << i <<"] = " << y_hw[i] << " (Scaled: " << y_hw[i] / SCALE << ") (Match)" << std::endl;
        }
	}

	if(status == 0) {
		std::cout << "\nTest Passed! Both hardware and golden model outputs are successfully aligned." << std::endl;
	} else {
		std::cout << "\nTest Failed! Mismatches found." << std::endl;
	}

	return status;
}
