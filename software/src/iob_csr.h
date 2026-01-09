// SPDX-FileCopyrightText: 2025 IObundle
// SPDX-License-Identifier: MIT
//
// =============================================================================
// FATORI-V: RISC-V CSR Access Library for Performance and Fault Tolerance
// =============================================================================
//
// This library provides inline functions to read RISC-V CSRs for:
// 1. Standard performance counters (mcycle, minstret)
// 2. Hardware Performance Monitors (HPM counters 3-12)
// 3. FATORI Fault Tolerance Metrics (Layer-gated, 0xBC0-0xBC8)
//
// FATORI FAULT TOLERANCE LAYERS:
// -------------------------------
// Layer 0: No fault tolerance metrics (baseline)
// Layer 1: Basic error counting
//          - Total errors, minor errors, major errors
//          - CSRs: 0xBC0 (err_cnt), 0xBC1 (minor_cnt), 0xBC2 (major_cnt)
//
// Layer 2: Correction tracking
//          - Count of errors corrected by redundancy
//          - CSRs: + 0xBC3 (corrected_cnt)
//
// Layer 3: Detection latency
//          - Cycles from injection to first detection
//          - CSRs: + 0xBC4 (cycles_min), 0xBC5 (cycles_maj), 0xBC6
//          (detect_latency)
//
// Layer 4: Latency statistics
//          - Running sum and count for computing average latency
//          - CSRs: + 0xBC7 (latency_sum), 0xBC8 (latency_cnt)
//          - Software computes average: latency_sum / latency_cnt
//
// CONFIGURATION:
// --------------
// Set FATORI_FT_LAYER at compile time (0-4) to enable corresponding metrics.
// This must match the hardware FATORI_FT_LAYER setting.
// Example: -DFATORI_FT_LAYER=3 enables Layers 1-3.
//
// =============================================================================

#ifndef IOB_CSR_H
#define IOB_CSR_H

#include "iob_printf.h"
#include "iob_uart.h"
#include "metrics_config.h"
#include <stdint.h>
#include <string.h>

//=============================================================================
// CSR Read Macro
//=============================================================================

#define read_csr_num(csr_num)                                                  \
  ({                                                                           \
    uint32_t __tmp;                                                            \
    asm volatile("csrr %0, %1" : "=r"(__tmp) : "i"(csr_num));                  \
    __tmp;                                                                     \
  })

//=============================================================================
// Standard RISC-V Performance Counters (Always Available)
//=============================================================================

// --- mcycle: Cycle counter (64-bit) ---
static inline uint32_t read_mcycle_low(void) { return read_csr_num(0xB00); }
static inline uint32_t read_mcycle_high(void) { return read_csr_num(0xB80); }

static inline void print_mcycle(void) {
  uint32_t hi = read_mcycle_high();
  uint32_t lo = read_mcycle_low();
  printf("mcycle: 0x%08x%08x\n", hi, lo);
}

// --- minstret: Instruction counter (64-bit) ---
static inline uint32_t read_minstret_low(void) { return read_csr_num(0xB02); }
static inline uint32_t read_minstret_high(void) { return read_csr_num(0xB82); }

static inline void print_minstret(void) {
  uint32_t hi = read_minstret_high();
  uint32_t lo = read_minstret_low();
  printf("minstret: 0x%08x%08x\n", hi, lo);
}

//=============================================================================
// Hardware Performance Monitor (HPM) Counters (mhpmcounter3-12)
// These are standard 32-bit RISC-V counters for microarchitecture events
//=============================================================================

// --- mhpmcounter3: LSU Busy Cycles ---
static inline uint32_t read_hpm_lsu_busy(void) { return read_csr_num(0xB03); }

static inline void print_hpm_lsu_busy(void) {
  uint32_t val = read_hpm_lsu_busy();
  printf("hpm_lsu_busy: 0x%08x\n", val);
}

// --- mhpmcounter4: I-Fetch Stall Cycles ---
static inline uint32_t read_hpm_ifetch_stall(void) {
  return read_csr_num(0xB04);
}

static inline void print_hpm_ifetch_stall(void) {
  uint32_t val = read_hpm_ifetch_stall();
  printf("hpm_ifetch_stall: 0x%08x\n", val);
}

// --- mhpmcounter5: Load Operations ---
static inline uint32_t read_hpm_loads(void) { return read_csr_num(0xB05); }

static inline void print_hpm_loads(void) {
  uint32_t val = read_hpm_loads();
  printf("hpm_loads: 0x%08x\n", val);
}

// --- mhpmcounter6: Store Operations ---
static inline uint32_t read_hpm_stores(void) { return read_csr_num(0xB06); }

static inline void print_hpm_stores(void) {
  uint32_t val = read_hpm_stores();
  printf("hpm_stores: 0x%08x\n", val);
}

// --- mhpmcounter7: Jump Instructions ---
static inline uint32_t read_hpm_jumps(void) { return read_csr_num(0xB07); }

static inline void print_hpm_jumps(void) {
  uint32_t val = read_hpm_jumps();
  printf("hpm_jumps: 0x%08x\n", val);
}

// --- mhpmcounter8: Branch Instructions (Total) ---
static inline uint32_t read_hpm_branches(void) { return read_csr_num(0xB08); }

static inline void print_hpm_branches(void) {
  uint32_t val = read_hpm_branches();
  printf("hpm_branches: 0x%08x\n", val);
}

// --- mhpmcounter9: Branches Taken ---
static inline uint32_t read_hpm_branches_taken(void) {
  return read_csr_num(0xB09);
}

static inline void print_hpm_branches_taken(void) {
  uint32_t val = read_hpm_branches_taken();
  printf("hpm_branches_taken: 0x%08x\n", val);
}

// --- mhpmcounter10: Compressed Instructions (requires RV32C) ---
static inline uint32_t read_hpm_compressed(void) { return read_csr_num(0xB0A); }

static inline void print_hpm_compressed(void) {
  uint32_t val = read_hpm_compressed();
  printf("hpm_compressed: 0x%08x\n", val);
}

// --- mhpmcounter11: Multiply Stalls (requires RV32M) ---
static inline uint32_t read_hpm_multiply_stalls(void) {
  return read_csr_num(0xB0B);
}

static inline void print_hpm_multiply_stalls(void) {
  uint32_t val = read_hpm_multiply_stalls();
  printf("hpm_multiply_stalls: 0x%08x\n", val);
}

// --- mhpmcounter12: Divide Stalls (requires RV32M) ---
static inline uint32_t read_hpm_divide_stalls(void) {
  return read_csr_num(0xB0C);
}

static inline void print_hpm_divide_stalls(void) {
  uint32_t val = read_hpm_divide_stalls();
  printf("hpm_divide_stalls: 0x%08x\n", val);
}

//=============================================================================
// FATORI Fault Tolerance Metrics (Layer-Gated, Custom CSRs 0xBC0-0xBC8)
// These are read-only custom machine-mode CSRs for fault injection metrics
//=============================================================================

#if FATORI_FT_LAYER >= 1
//-----------------------------------------------------------------------------
// Layer 1: Basic Error Counting
//-----------------------------------------------------------------------------

// --- 0xBC1: Minor Error Count (16-bit) ---
static inline uint32_t read_fatori_minor_cnt(void) {
  return read_csr_num(0xBC1);
}

static inline void print_fatori_minor_cnt(void) {
  uint32_t val = read_fatori_minor_cnt();
  printf("fatori_minor_cnt: %u\n", val);
}

// --- 0xBC2: Major Error Count (16-bit) ---
static inline uint32_t read_fatori_major_cnt(void) {
  return read_csr_num(0xBC2);
}

static inline void print_fatori_major_cnt(void) {
  uint32_t val = read_fatori_major_cnt();
  printf("fatori_major_cnt: %u\n", val);
}

// --- 0xBC0: Total Error Count (computed as minor + major) ---
static inline uint32_t read_fatori_err_cnt(void) {
  // Compute total: minor_cnt (0xBC1) + major_cnt (0xBC2)
  return read_fatori_minor_cnt() + read_fatori_major_cnt();
}

static inline void print_fatori_err_cnt(void) {
  uint32_t val = read_fatori_err_cnt();
  printf("fatori_err_cnt: %u\n", val);
}
#endif // FATORI_FT_LAYER >= 1

#if FATORI_FT_LAYER >= 2
//-----------------------------------------------------------------------------
// Layer 2: Correction Tracking
//-----------------------------------------------------------------------------

// --- 0xBC3: Corrected Errors Count (16-bit) ---
static inline uint32_t read_fatori_corrected_cnt(void) {
  return read_csr_num(0xBC3);
}

static inline void print_fatori_corrected_cnt(void) {
  uint32_t val = read_fatori_corrected_cnt();
  printf("fatori_corrected_cnt: %u\n", val);
}
#endif // FATORI_FT_LAYER >= 2

#if FATORI_FT_LAYER >= 3
//-----------------------------------------------------------------------------
// Layer 3: Detection Latency
//-----------------------------------------------------------------------------

// --- 0xBC4: Cycles to First Minor Error (32-bit) ---
static inline uint32_t read_fatori_cycles_min(void) {
  return read_csr_num(0xBC4);
}

static inline void print_fatori_cycles_min(void) {
  uint32_t val = read_fatori_cycles_min();
  printf("fatori_cycles_min: %u cycles\n", val);
}

// --- 0xBC5: Cycles to First Major Error (32-bit) ---
static inline uint32_t read_fatori_cycles_maj(void) {
  return read_csr_num(0xBC5);
}

static inline void print_fatori_cycles_maj(void) {
  uint32_t val = read_fatori_cycles_maj();
  printf("fatori_cycles_maj: %u cycles\n", val);
}

// --- 0xBC6: Last Detection Latency (16-bit) ---
static inline uint32_t read_fatori_detect_latency(void) {
  return read_csr_num(0xBC6);
}

static inline void print_fatori_detect_latency(void) {
  uint32_t val = read_fatori_detect_latency();
  printf("fatori_detect_latency: %u cycles\n", val);
}
#endif // FATORI_FT_LAYER >= 3

#if FATORI_FT_LAYER >= 4
//-----------------------------------------------------------------------------
// Layer 4: Latency Statistics
//-----------------------------------------------------------------------------

// --- 0xBC7: Latency Sum (32-bit) ---
static inline uint32_t read_fatori_latency_sum(void) {
  return read_csr_num(0xBC7);
}

static inline void print_fatori_latency_sum(void) {
  uint32_t val = read_fatori_latency_sum();
  printf("fatori_latency_sum: %u\n", val);
}

// --- 0xBC8: Latency Count (16-bit) ---
static inline uint32_t read_fatori_latency_cnt(void) {
  return read_csr_num(0xBC8);
}

static inline void print_fatori_latency_cnt(void) {
  uint32_t val = read_fatori_latency_cnt();
  printf("fatori_latency_cnt: %u\n", val);
}

// --- Computed: Average Detection Latency (software-computed) ---
static inline float compute_avg_latency(void) {
  uint32_t sum = read_fatori_latency_sum();
  uint32_t cnt = read_fatori_latency_cnt();

  if (cnt == 0)
    return 0.0f;
  return (float)sum / (float)cnt;
}

static inline void print_avg_latency(void) {
  float avg = compute_avg_latency();
  printf("fatori_avg_latency: %.2f cycles\n", avg);
}
#endif // FATORI_FT_LAYER >= 4

//=============================================================================
// Print Functions: Display All Available Counters
//=============================================================================

// Print all standard performance counters
static inline void print_all_standard_csrs(void) {
  uart_puts("\n=== Standard Performance Counters ===\n");
  print_mcycle();
  print_minstret();
}

// Print all HPM counters
static inline void print_all_hpm_csrs(void) {
  uart_puts("\n=== HPM Counters ===\n");
  print_hpm_lsu_busy();
  print_hpm_ifetch_stall();
  print_hpm_loads();
  print_hpm_stores();
  print_hpm_jumps();
  print_hpm_branches();
  print_hpm_branches_taken();
  print_hpm_compressed();
  print_hpm_multiply_stalls();
  print_hpm_divide_stalls();
}

// Print all FATORI fault tolerance metrics (layer-gated)
static inline void print_all_fatori_csrs(void) {
#if FATORI_FT_LAYER >= 1
  uart_puts("\n=== FATORI Fault Tolerance Metrics ===\n");
  uart_puts("Layer 1: Error Counting\n");
  print_fatori_err_cnt();
  print_fatori_minor_cnt();
  print_fatori_major_cnt();
#endif

#if FATORI_FT_LAYER >= 2
  uart_puts("\nLayer 2: Correction Tracking\n");
  print_fatori_corrected_cnt();
#endif

#if FATORI_FT_LAYER >= 3
  uart_puts("\nLayer 3: Detection Latency\n");
  print_fatori_cycles_min();
  print_fatori_cycles_maj();
  print_fatori_detect_latency();
#endif

#if FATORI_FT_LAYER >= 4
  uart_puts("\nLayer 4: Latency Statistics\n");
  print_fatori_latency_sum();
  print_fatori_latency_cnt();
  print_avg_latency();
#endif
}

// Print ALL available CSRs
static inline void print_all_csrs(void) {
  uart_puts("\n=================================================\n");
  uart_puts("CSRs - FATORI_FT_LAYER = ");
  char layer_str[2];
  layer_str[0] = '0' + FATORI_FT_LAYER;
  layer_str[1] = '\0';
  uart_puts(layer_str);
  uart_puts("\n");

  uart_puts("\n=== HPM Counters ===\n");
  print_all_standard_csrs();
  print_all_hpm_csrs();
  print_all_fatori_csrs();
  uart_puts("\n\n");
}

//=============================================================================
// Buffer Write Functions: Serialize CSRs for UART Transfer
//=============================================================================

// Helper: Append formatted string to buffer (baremetal-safe)
// Assumes METRICS_BUFFER_SIZE is defined by caller
#ifndef METRICS_BUFFER_SIZE
#define METRICS_BUFFER_SIZE 8192
#endif

static inline int append_to_buffer(char *buffer, int offset, const char *format,
                                   ...) {
  va_list args;
  va_start(args, format);

  // Calculate remaining space in buffer
  int remaining = METRICS_BUFFER_SIZE - offset;
  if (remaining <= 0) {
    va_end(args);
    return offset; // Buffer full, no more writes
  }

  // Use bounds-checked vsnprintf_ from iob_printf.h
  int written = vsnprintf_(buffer + offset, remaining, format, args);
  va_end(args);

  // vsnprintf_ returns number of chars that would be written (excluding \0)
  // Cap at remaining space to prevent overflow
  if (written > remaining - 1) {
    written = remaining - 1;
  }

  return offset + written;
}

// Write all standard CSRs to buffer
static inline int write_standard_csrs_to_buffer(char *buffer, int offset,
                                                const char *stage) {
  uint32_t mcycle_hi = read_mcycle_high();
  uint32_t mcycle_lo = read_mcycle_low();
  uint32_t minstret_hi = read_minstret_high();
  uint32_t minstret_lo = read_minstret_low();

  offset = append_to_buffer(buffer, offset, "[%s] mcycle,0x%08x%08x\n", stage,
                            mcycle_hi, mcycle_lo);
  offset = append_to_buffer(buffer, offset, "[%s] minstret,0x%08x%08x\n", stage,
                            minstret_hi, minstret_lo);
  return offset;
}

// Write all HPM CSRs to buffer
static inline int write_hpm_csrs_to_buffer(char *buffer, int offset,
                                           const char *stage) {
  offset = append_to_buffer(buffer, offset, "[%s] hpm_lsu_busy,0x%08x\n", stage,
                            read_hpm_lsu_busy());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_ifetch_stall,0x%08x\n",
                            stage, read_hpm_ifetch_stall());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_loads,0x%08x\n", stage,
                            read_hpm_loads());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_stores,0x%08x\n", stage,
                            read_hpm_stores());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_jumps,0x%08x\n", stage,
                            read_hpm_jumps());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_branches,0x%08x\n", stage,
                            read_hpm_branches());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_branches_taken,0x%08x\n",
                            stage, read_hpm_branches_taken());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_compressed,0x%08x\n",
                            stage, read_hpm_compressed());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_multiply_stalls,0x%08x\n",
                            stage, read_hpm_multiply_stalls());
  offset = append_to_buffer(buffer, offset, "[%s] hpm_divide_stalls,0x%08x\n",
                            stage, read_hpm_divide_stalls());
  return offset;
}

// Write all FATORI CSRs to buffer (layer-gated)
static inline int write_fatori_csrs_to_buffer(char *buffer, int offset,
                                              const char *stage) {
#if FATORI_FT_LAYER >= 1
  offset = append_to_buffer(buffer, offset, "[%s] fatori_err_cnt,%u\n", stage,
                            read_fatori_err_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_minor_cnt,%u\n", stage,
                            read_fatori_minor_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_major_cnt,%u\n", stage,
                            read_fatori_major_cnt());
#endif

#if FATORI_FT_LAYER >= 2
  offset = append_to_buffer(buffer, offset, "[%s] fatori_corrected_cnt,%u\n",
                            stage, read_fatori_corrected_cnt());
#endif

#if FATORI_FT_LAYER >= 3
  offset = append_to_buffer(buffer, offset, "[%s] fatori_cycles_min,%u\n",
                            stage, read_fatori_cycles_min());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_cycles_maj,%u\n",
                            stage, read_fatori_cycles_maj());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_detect_latency,%u\n",
                            stage, read_fatori_detect_latency());
#endif

#if FATORI_FT_LAYER >= 4
  offset = append_to_buffer(buffer, offset, "[%s] fatori_latency_sum,%u\n",
                            stage, read_fatori_latency_sum());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_latency_cnt,%u\n",
                            stage, read_fatori_latency_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_avg_latency,%.2f\n",
                            stage, compute_avg_latency());
#endif

  return offset;
}

// Write ALL CSRs to buffer with stage label
// Returns: number of bytes written to buffer
static inline int write_all_csrs_to_buffer(char *buffer, int offset,
                                           const char *stage) {
  offset = write_standard_csrs_to_buffer(buffer, offset, stage);
  offset = write_hpm_csrs_to_buffer(buffer, offset, stage);
  offset = write_fatori_csrs_to_buffer(buffer, offset, stage);
  return offset;
}

#endif // IOB_CSR_H