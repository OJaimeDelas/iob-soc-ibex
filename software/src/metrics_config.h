//===============================================================================
// FATORI-V • Metrics Configuration
// File: metrics_config.h
//------------------------------------------------------------------------------
// Metrics layer and FI configuration
//===============================================================================

#ifndef METRICS_CONFIG_H
#define METRICS_CONFIG_H

// Metrics collection level (0-5)
// 0: Minimal, 1: Basic, 2: Error, 3: Mitigation, 4: Full FI, 5: Latency
#ifndef METRICS_LAYER
#define METRICS_LAYER 5
#endif

// Fault injection enabled flag
#ifndef FATORI_FI
#define FATORI_FI 1
#endif

#endif // METRICS_CONFIG_H
