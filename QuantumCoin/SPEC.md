# QuantumCoin Specification

## Overview
**QuantumCoin** is a Bitcoin Core fork with modified consensus parameters for faster block times and independent network identity.

## Base: Bitcoin Core v28.0 (modified)

---

## Critical File Checklist

### 1. src/kernel/chainparams.cpp ✅
| Parameter | Bitcoin | QuantumCoin |
|-----------|---------|-------------|
| Mainnet Magic Bytes | `0xf9beb4d9` | `0xf0514321` |
| Testnet Magic Bytes | `0x0b110907` | `0x0b514321` |
| Signet Magic Bytes | `0x0b110907` | `0xf0514321` |
| Regtest Magic Bytes | `0xfabfb431` | `0xfa514321` |
| Mainnet Port | 8333 | **9333** |
| Testnet Port | 18333 | **19333** |
| Signet Port | 38333 | **49333** |
| Regtest Port | 18444 | **19444** |
| Block Time | 600s | **60s** |
| Difficulty Timespan | 14 days | **1 day** |
| Difficulty Interval | 2016 blocks | **1440 blocks** |

**Genesis Block**: Custom genesis block with new timestamp (placeholder for mining).

### 2. src/consensus/amount.h ✅
| Parameter | Value |
|-----------|-------|
| COIN | 100,000,000 satoshis |
| MAX_MONEY | 21,000,000 QTC |
| Max Supply | 21,000,000 QTC |

*No changes needed - same as Bitcoin.*

### 3. src/policy/policy.h ✅
| Parameter | Value |
|-----------|-------|
| DEFAULT_BLOCK_MAX_WEIGHT | 4,000,000 (unchanged) |
| DEFAULT_MIN_RELAY_TX_FEE | 100 (unchanged) |
| DUST_RELAY_TX_FEE | 3,000 (unchanged) |

*No changes needed - policy follows Bitcoin.*

### 4. CMakeLists.txt ✅
| Parameter | Bitcoin | QuantumCoin |
|-----------|---------|-------------|
| CLIENT_NAME | Bitcoin Core | **QuantumCoin** |
| VERSION | 28.0 | **1.0.0** |
| DESCRIPTION | Bitcoin client | **QuantumCoin P2P** |
| HOMEPAGE | bitcoin.org | **quantumcoin.network** |
| BUGREPORT | github.com/bitcoin | **github.com/quantumcoin** |

---

## Network Configuration

| Network | P2P Port | RPC Port | Magic Bytes |
|---------|---------|----------|-------------|
| Mainnet | 9333 | 9332 | `F0514321` |
| Testnet | 19333 | 19332 | `0B514321` |
| Signet | 49333 | 49332 | `F0514321` |
| Regtest | 19444 | 19443 | `FA514321` |

---

## Consensus Parameters

### Block Time & Difficulty
| Parameter | Bitcoin | QuantumCoin |
|-----------|---------|-------------|
| Target Block Time | 10 minutes | **1 minute** |
| Difficulty Adjustment | 2016 blocks / 2 weeks | **1440 blocks / 1 day** |
| Target Timespan | 14 days | **1 day** |
| Block Hash Algorithm | SHA-256 | SHA-256 |

### Rewards
| Parameter | Value |
|-----------|-------|
| Initial Reward | 50 QTC |
| Halving Interval | 210,000 blocks |
| Max Supply | 21,000,000 QTC |
| Subsidy Halving | 50 → 25 → 12.5 → ... |

---

## Address Prefixes (Unchanged)
- P2PKH Mainnet: `1` prefix
- P2PKH Testnet: `m` or `n` prefix
- P2SH Mainnet: `3` prefix
- Bech32 Mainnet: `qc1` prefix
- Bech32 Testnet: `tb1` prefix (unchanged)

---

## BIP9 Deployment Periods
| Network | Deployment Period |
|---------|-------------------|
| Mainnet | 1440 blocks |
| Testnet | 1440 blocks |
| Signet | 1440 blocks |
| Regtest | 144 blocks |

---

## Building QuantumCoin

### Prerequisites (Ubuntu/Debian)
```bash
sudo apt-get install build-essential cmake libtool autotools-dev automake \
    pkg-config bsdmainutils python3 libsqlite3-dev libboost-all-dev \
    libevent-dev libssl-dev libcap-dev libseccomp-dev libnatpmp-dev
```

### Build Steps
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Binary Names
- Daemon: `quantumcoind`
- CLI: `quantumcoin-cli`
- Qt Wallet: `quantumcoin-qt`
- Benchmark: `quantumcoin-benchmark`

---

## Genesis Block

**Timestamp**: "QuantumCoin Launches: First Block Mined in Historic Moment for Crypto"

**Status**: Placeholder - requires mining

**Mining**: Run `contrib/genesisminer.py` to generate genesis block parameters.

---

## Known Issues

1. **Genesis Block Not Yet Mined**: The genesis block hash and merkle root are placeholders. Run the genesis miner before production use.

2. **No Seed Nodes**: DNS seeds need to be set up for peer discovery.

3. **Same Public Key**: Genesis coinbase uses same public key as Bitcoin for compatibility.

---

## License
MIT License (same as Bitcoin Core)