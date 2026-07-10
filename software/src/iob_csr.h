// =============================================================================
// FATORI-V • Software Layer CSR Access Library
// File: iob_csr.h
// -----------------------------------------------------------------------------
// Inline read functions for all RISC-V CSRs: standard counters, HPM, FATORI.
// =============================================================================
// SPDX-FileCopyrightText: 2025 IObundle
// SPDX-License-Identifier: MIT

#ifndef IOB_CSR_H
#define IOB_CSR_H

#include "iob_printf.h"
#include "iob_uart.h"
#include "metrics_config.h"
#include <stdint.h>
#include <string.h>

// =============================================================================
// METRICS_LAYER DEFINITIONS
// =============================================================================
//
// Layer 0: Baseline - only mcycle/minstret (no HPM, no FATORI)
//          CSRs: 0xB00 (mcycle), 0xB02 (minstret) + high halves
//
// Layer 1: Performance Monitoring - adds HPM counters
//          CSRs: + 0xB03-0xB0C (mhpmcounter3-12)
//          Requires: FATORI_MHPMCOUNTER_NUM >= 10 in hardware
//
// Layer 2: Basic Error Counting - adds FATORI error counters
//          CSRs: + 0xBC1 (minor_cnt), 0xBC2 (major_cnt)
//          CSRs (FATORI_FI only): + 0xBC3 (reg_inj_cnt), 0xBC4 (logic_inj_cnt)
//          Requires: FATORI_FT_LAYER_1 in hardware
//
// Layer 3: Correction Tracking - adds correction and major breakdown
//          CSRs: + 0xBC5 (corrected_cnt), 0xBC6 (major_internal_cnt),
//                  0xBC7 (major_bus_cnt), 0xBC8 (double_fault_cnt)
//          Requires: FATORI_FT_LAYER_1 + _2 in hardware
//
// Layer 4: Detection Latency - adds timing metrics
//          CSRs: + 0xBC9 (cycles_min), 0xBCA (cycles_maj),
//                  0xBCB (detect_latency)
//          Requires: FATORI_FT_LAYER_1 + _2 + _3 in hardware
//
// Layer 5: Latency Statistics - adds statistical accumulators
//          CSRs: + 0xBCC (latency_sum), 0xBCD (latency_cnt)
//          Software computes average: latency_sum / latency_cnt
//          Requires: FATORI_FT_LAYER_1 + _2 + _3 + _4 in hardware
//
// =============================================================================

// =============================================================================
// CSR Read Macro
// =============================================================================

#define read_csr_num(csr_num)                                                  \
  ({                                                                           \
    uint32_t __tmp;                                                            \
    asm volatile("csrr %0, %1" : "=r"(__tmp) : "i"(csr_num));                  \
    __tmp;                                                                     \
  })

// =============================================================================
// Standard RISC-V Performance Counters (Always Available — Layer 0+)
// =============================================================================

static inline uint32_t read_mcycle_low(void) { return read_csr_num(0xB00); }
static inline uint32_t read_mcycle_high(void) { return read_csr_num(0xB80); }
static inline uint32_t read_minstret_low(void) { return read_csr_num(0xB02); }
static inline uint32_t read_minstret_high(void) { return read_csr_num(0xB82); }

static inline void print_mcycle(void) {
  uint32_t hi = read_mcycle_high();
  uint32_t lo = read_mcycle_low();
  printf("mcycle: 0x%08x%08x\n", hi, lo);
}

static inline void print_minstret(void) {
  uint32_t hi = read_minstret_high();
  uint32_t lo = read_minstret_low();
  printf("minstret: 0x%08x%08x\n", hi, lo);
}

// =============================================================================
// HPM Counters (mhpmcounter3-12) — Layer 1+
// =============================================================================

#if METRICS_LAYER >= 1

static inline uint32_t read_hpm_lsu_busy(void) { return read_csr_num(0xB03); }
static inline uint32_t read_hpm_ifetch_stall(void) {
  return read_csr_num(0xB04);
}
static inline uint32_t read_hpm_loads(void) { return read_csr_num(0xB05); }
static inline uint32_t read_hpm_stores(void) { return read_csr_num(0xB06); }
static inline uint32_t read_hpm_jumps(void) { return read_csr_num(0xB07); }
static inline uint32_t read_hpm_branches(void) { return read_csr_num(0xB08); }
static inline uint32_t read_hpm_branches_taken(void) {
  return read_csr_num(0xB09);
}
static inline uint32_t read_hpm_compressed(void) { return read_csr_num(0xB0A); }
static inline uint32_t read_hpm_multiply_stalls(void) {
  return read_csr_num(0xB0B);
}
static inline uint32_t read_hpm_divide_stalls(void) {
  return read_csr_num(0xB0C);
}

static inline void print_hpm_lsu_busy(void) {
  uint32_t val = read_hpm_lsu_busy();
  printf("hpm_lsu_busy: 0x%08x\n", val);
}

static inline void print_hpm_ifetch_stall(void) {
  uint32_t val = read_hpm_ifetch_stall();
  printf("hpm_ifetch_stall: 0x%08x\n", val);
}

static inline void print_hpm_loads(void) {
  uint32_t val = read_hpm_loads();
  printf("hpm_loads: 0x%08x\n", val);
}

static inline void print_hpm_stores(void) {
  uint32_t val = read_hpm_stores();
  printf("hpm_stores: 0x%08x\n", val);
}

static inline void print_hpm_jumps(void) {
  uint32_t val = read_hpm_jumps();
  printf("hpm_jumps: 0x%08x\n", val);
}

static inline void print_hpm_branches(void) {
  uint32_t val = read_hpm_branches();
  printf("hpm_branches: 0x%08x\n", val);
}

static inline void print_hpm_branches_taken(void) {
  uint32_t val = read_hpm_branches_taken();
  printf("hpm_branches_taken: 0x%08x\n", val);
}

static inline void print_hpm_compressed(void) {
  uint32_t val = read_hpm_compressed();
  printf("hpm_compressed: 0x%08x\n", val);
}

static inline void print_hpm_multiply_stalls(void) {
  uint32_t val = read_hpm_multiply_stalls();
  printf("hpm_multiply_stalls: 0x%08x\n", val);
}

static inline void print_hpm_divide_stalls(void) {
  uint32_t val = read_hpm_divide_stalls();
  printf("hpm_divide_stalls: 0x%08x\n", val);
}

#endif // METRICS_LAYER >= 1

// =============================================================================
// FATORI Fault Tolerance Metrics — Layer 2+
// Custom read-only machine-mode CSRs, 0xBC1–0xBCD
// =============================================================================

#if METRICS_LAYER >= 2
// -----------------------------------------------------------------------------
// Layer 2: Basic Error Counting
// Requires: FATORI_FT_LAYER_1 in hardware
// -----------------------------------------------------------------------------

// 0xBC1: Minor Error Count (16-bit)
static inline uint32_t read_fatori_minor_cnt(void) {
  return read_csr_num(0xBC1);
}

static inline void print_fatori_minor_cnt(void) {
  uint32_t val = read_fatori_minor_cnt();
  printf("fatori_minor_cnt: %u\n", val);
}

// 0xBC2: Major Error Count (16-bit)
static inline uint32_t read_fatori_major_cnt(void) {
  return read_csr_num(0xBC2);
}

static inline void print_fatori_major_cnt(void) {
  uint32_t val = read_fatori_major_cnt();
  printf("fatori_major_cnt: %u\n", val);
}

// =============================================================================
// FATORI Fault Injection Counters — Gated by FATORI_FI
// These CSRs only exist when FATORI_FI is enabled in hardware
// =============================================================================

#if FATORI_FI
// -----------------------------------------------------------------------------
// Fault Injection Metrics (inside FATORI_FT_LAYER_1)
// Reading these without FATORI_FI causes illegal instruction trap
// -----------------------------------------------------------------------------

// 0xBC3: Register injection count
static inline uint32_t read_fatori_reg_inj_cnt(void) {
  return read_csr_num(0xBC3);
}

static inline void print_fatori_reg_inj_cnt(void) {
  uint32_t val = read_fatori_reg_inj_cnt();
  printf("fatori_reg_inj_cnt: %u\n", val);
}

// 0xBC4: Logic injection count
static inline uint32_t read_fatori_logic_inj_cnt(void) {
  return read_csr_num(0xBC4);
}

static inline void print_fatori_logic_inj_cnt(void) {
  uint32_t val = read_fatori_logic_inj_cnt();
  printf("fatori_logic_inj_cnt: %u\n", val);
}

#endif // FATORI_FI

#endif // METRICS_LAYER >= 2

#if METRICS_LAYER >= 3
// -----------------------------------------------------------------------------
// Layer 3: Correction Tracking + Major Breakdown
// Requires: FATORI_FT_LAYER_1 + _2 in hardware
// -----------------------------------------------------------------------------

// 0xBC5: Corrected Error Count
static inline uint32_t read_fatori_corrected_cnt(void) {
  return read_csr_num(0xBC5);
}

static inline void print_fatori_corrected_cnt(void) {
  uint32_t val = read_fatori_corrected_cnt();
  printf("fatori_corrected_cnt: %u\n", val);
}

// 0xBC6: Internal Major Error Count
static inline uint32_t read_fatori_major_internal_cnt(void) {
  return read_csr_num(0xBC6);
}

static inline void print_fatori_major_internal_cnt(void) {
  uint32_t val = read_fatori_major_internal_cnt();
  printf("fatori_major_internal_cnt: %u\n", val);
}

// 0xBC7: Bus Major Error Count
static inline uint32_t read_fatori_major_bus_cnt(void) {
  return read_csr_num(0xBC7);
}

static inline void print_fatori_major_bus_cnt(void) {
  uint32_t val = read_fatori_major_bus_cnt();
  printf("fatori_major_bus_cnt: %u\n", val);
}

// 0xBC8: Double Fault Count
static inline uint32_t read_fatori_double_fault_cnt(void) {
  return read_csr_num(0xBC8);
}

static inline void print_fatori_double_fault_cnt(void) {
  uint32_t val = read_fatori_double_fault_cnt();
  printf("fatori_double_fault_cnt: %u\n", val);
}

#endif // METRICS_LAYER >= 3

#if METRICS_LAYER >= 4
// -----------------------------------------------------------------------------
// Layer 4: Detection Latency
// Requires: FATORI_FT_LAYER_1 + _2 + _3 in hardware
// -----------------------------------------------------------------------------

// 0xBC9: Cycles to first minor error
static inline uint32_t read_fatori_cycles_min(void) {
  return read_csr_num(0xBC9);
}

static inline void print_fatori_cycles_min(void) {
  uint32_t val = read_fatori_cycles_min();
  printf("fatori_cycles_min: %u\n", val);
}

// 0xBCA: Cycles to first major error
static inline uint32_t read_fatori_cycles_maj(void) {
  return read_csr_num(0xBCA);
}

static inline void print_fatori_cycles_maj(void) {
  uint32_t val = read_fatori_cycles_maj();
  printf("fatori_cycles_maj: %u\n", val);
}

// 0xBCB: Last injection-to-detection latency
static inline uint32_t read_fatori_detect_latency(void) {
  return read_csr_num(0xBCB);
}

static inline void print_fatori_detect_latency(void) {
  uint32_t val = read_fatori_detect_latency();
  printf("fatori_detect_latency: %u\n", val);
}

#endif // METRICS_LAYER >= 4

#if METRICS_LAYER >= 5
// -----------------------------------------------------------------------------
// Layer 5: Latency Statistics
// Requires: FATORI_FT_LAYER_1 + _2 + _3 + _4 in hardware
// -----------------------------------------------------------------------------

// 0xBCC: Accumulated detection latency sum
static inline uint32_t read_fatori_latency_sum(void) {
  return read_csr_num(0xBCC);
}

static inline void print_fatori_latency_sum(void) {
  uint32_t val = read_fatori_latency_sum();
  printf("fatori_latency_sum: %u\n", val);
}

// 0xBCD: Detection event count
static inline uint32_t read_fatori_latency_cnt(void) {
  return read_csr_num(0xBCD);
}

static inline void print_fatori_latency_cnt(void) {
  uint32_t val = read_fatori_latency_cnt();
  printf("fatori_latency_cnt: %u\n", val);
}

// Computed: Average Detection Latency (software-computed)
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

#endif // METRICS_LAYER >= 5

// =============================================================================
// Aggregated Print Functions
// =============================================================================

static inline void print_all_standard_csrs(void) {
  uart_puts("\n=== Standard Performance Counters ===\n");
  print_mcycle();
  print_minstret();
}

static inline void print_all_hpm_csrs(void) {
#if METRICS_LAYER >= 1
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
#endif
}

static inline void print_all_fatori_csrs(void) {
#if METRICS_LAYER >= 2
  uart_puts("\n=== FATORI Fault Tolerance Metrics ===\n");
  uart_puts("Layer 2: Error Counting\n");
  print_fatori_minor_cnt();
  print_fatori_major_cnt();

#if FATORI_FI
  uart_puts("\nFault Injection Counters (FATORI_FI enabled)\n");
  print_fatori_reg_inj_cnt();
  print_fatori_logic_inj_cnt();
#endif
#endif

#if METRICS_LAYER >= 3
  uart_puts("\nLayer 3: Correction + Major Breakdown\n");
  print_fatori_corrected_cnt();
  print_fatori_major_internal_cnt();
  print_fatori_major_bus_cnt();
  print_fatori_double_fault_cnt();
#endif

#if METRICS_LAYER >= 4
  uart_puts("\nLayer 4: Detection Latency\n");
  print_fatori_cycles_min();
  print_fatori_cycles_maj();
  print_fatori_detect_latency();
#endif

#if METRICS_LAYER >= 5
  uart_puts("\nLayer 5: Latency Statistics\n");
  print_fatori_latency_sum();
  print_fatori_latency_cnt();
  print_avg_latency();
#endif
}

static inline void print_all_csrs(void) {
  uart_puts("\n=================================================\n");
  uart_puts("CSRs - METRICS_LAYER = ");
  char layer_str[2];
  layer_str[0] = '0' + METRICS_LAYER;
  layer_str[1] = '\0';
  uart_puts(layer_str);
  uart_puts("\n");

  print_all_standard_csrs();
  print_all_hpm_csrs();
  print_all_fatori_csrs();
  uart_puts("\n\n");
}

// =============================================================================
// Buffer Serialisation Functions (for UART file transfer via metrics.txt)
// =============================================================================

#ifndef METRICS_BUFFER_SIZE
#define METRICS_BUFFER_SIZE 8192
#endif

// Append formatted string to buffer (baremetal-safe)
static inline int append_to_buffer(char *buffer, int offset, const char *format,
                                   ...) {
  va_list args;
  va_start(args, format);

  int remaining = METRICS_BUFFER_SIZE - offset;
  if (remaining <= 0) {
    va_end(args);
    return offset;
  }

  int written = vsnprintf_(buffer + offset, remaining, format, args);
  va_end(args);

  if (written > remaining - 1) {
    written = remaining - 1;
  }

  return offset + written;
}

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

static inline int write_hpm_csrs_to_buffer(char *buffer, int offset,
                                           const char *stage) {
#if METRICS_LAYER >= 1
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
#endif
  return offset;
}

static inline int write_fatori_csrs_to_buffer(char *buffer, int offset,
                                              const char *stage) {
#if METRICS_LAYER >= 2
  offset = append_to_buffer(buffer, offset, "[%s] fatori_minor_cnt,%u\n", stage,
                            read_fatori_minor_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_major_cnt,%u\n", stage,
                            read_fatori_major_cnt());

#if FATORI_FI
  offset = append_to_buffer(buffer, offset, "[%s] fatori_reg_inj_cnt,%u\n",
                            stage, read_fatori_reg_inj_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_logic_inj_cnt,%u\n",
                            stage, read_fatori_logic_inj_cnt());
#endif
#endif

#if METRICS_LAYER >= 3
  offset = append_to_buffer(buffer, offset, "[%s] fatori_corrected_cnt,%u\n",
                            stage, read_fatori_corrected_cnt());
  offset =
      append_to_buffer(buffer, offset, "[%s] fatori_major_internal_cnt,%u\n",
                       stage, read_fatori_major_internal_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_major_bus_cnt,%u\n",
                            stage, read_fatori_major_bus_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_double_fault_cnt,%u\n",
                            stage, read_fatori_double_fault_cnt());
#endif

#if METRICS_LAYER >= 4
  offset = append_to_buffer(buffer, offset, "[%s] fatori_cycles_min,%u\n",
                            stage, read_fatori_cycles_min());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_cycles_maj,%u\n",
                            stage, read_fatori_cycles_maj());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_detect_latency,%u\n",
                            stage, read_fatori_detect_latency());
#endif

#if METRICS_LAYER >= 5
  offset = append_to_buffer(buffer, offset, "[%s] fatori_latency_sum,%u\n",
                            stage, read_fatori_latency_sum());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_latency_cnt,%u\n",
                            stage, read_fatori_latency_cnt());
  offset = append_to_buffer(buffer, offset, "[%s] fatori_avg_latency,%.2f\n",
                            stage, compute_avg_latency());
#endif

  return offset;
}

static inline int write_all_csrs_to_buffer(char *buffer, int offset,
                                           const char *stage) {
  offset = write_standard_csrs_to_buffer(buffer, offset, stage);
  offset = write_hpm_csrs_to_buffer(buffer, offset, stage);
  offset = write_fatori_csrs_to_buffer(buffer, offset, stage);
  return offset;
}

#endif // IOB_CSR_H