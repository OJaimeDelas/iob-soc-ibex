// SPDX-License-Identifier: MIT
// Simple interface for benchmark metrics export

#ifndef BENCHMARK_METRICS_H
#define BENCHMARK_METRICS_H

#include <stdint.h>

//=============================================================================
// OPTIONAL BENCHMARK METRICS INTERFACE
//=============================================================================
// Benchmarks can optionally implement this function to export metrics directly.
// If not implemented, metrics will be skipped or parsed from console output.
//
// Usage in benchmark code:
//   int get_benchmark_metrics(char *buffer, int offset);
//
// Returns: new offset after writing metrics
//
// Format: Write metrics as CSV lines to buffer:
//   [benchmark] metric_name,value\n
//=============================================================================

// Check if benchmark provides metrics getter
// This is a weak symbol that benchmarks can override
int get_benchmark_metrics(char *buffer, int offset) __attribute__((weak));

#endif // BENCHMARK_METRICS_H