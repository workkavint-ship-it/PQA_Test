# LatencyMonitor

Collects round-trip times reported by the benchmark clients and keeps a rolling window of the most recent ones.

## Configuration

| Key | Default | Description |
|---|---|---|
| `window` | 100 | Number of samples kept in the rolling window |
| `threshold` | 5000 | Latency in microseconds above which a sample counts as slow |

The threshold can also be set at build time with `-DPLUGIN_LATENCYMONITOR_THRESHOLD=<value>`.

## JSON-RPC methods

| Method | Parameters | Result |
|---|---|---|
| `LatencyMonitor.1.report` | `{"value": <microseconds>}` | none |
| `LatencyMonitor.1.summary` | none | `{"count", "average", "minimum", "maximum", "p95", "slow"}` |
| `LatencyMonitor.1.reset` | none | none; clears the window |

`slow` is the number of samples in the window that are above `threshold`.
