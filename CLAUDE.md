# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Structure

This repository contains two related but distinct projects:

- **`QuantumCoin/`** — A Bitcoin Core v28.0 fork (C++/CMake) that forms the production node daemon. This is the primary codebase.
- **`bitcoin-seeder/`** — A DNS seeder crawler for the QuantumCoin P2P network (C++, standalone Makefile).
- **`quantumcoind-mainnet-x86_64`** — Pre-built mainnet binary.
- **`quantumcoin-repo.bundle`** — Git bundle of the full repo history.
- **`SPEC.md`** — Top-level spec describing both the Bitcoin Core fork parameters and a planned Python reimplementation (not yet present in the repo).

## Building QuantumCoin Core (C++)

### Ubuntu/Debian dependencies

```bash
sudo apt-get install build-essential cmake pkgconf python3 \
    libevent-dev libboost-dev libsqlite3-dev
```

### Build

```bash
cd QuantumCoin
cmake -B build
cmake --build build -j$(nproc)
```

Produced binaries (in `build/src/`): `quantumcoind`, `quantumcoin-cli`, `quantumcoin-qt`, `quantumcoin-tx`, `quantumcoin-wallet`.

### Run unit tests

```bash
cd QuantumCoin
ctest --test-dir build
```

### Run functional/integration tests

```bash
cd QuantumCoin
build/test/functional/test_runner.py
```

Run a single functional test:

```bash
build/test/functional/test_runner.py test/functional/<test_name>.py
```

## Building the DNS Seeder

```bash
cd bitcoin-seeder
make
./dnsseed -h dnsseed.quantumcoin.io -n <your-vps-hostname>
```

## Key Differences from Bitcoin Core

All QuantumCoin-specific consensus changes live in two files:

| File | What changed |
|------|-------------|
| `src/kernel/chainparams.cpp` | Magic bytes, ports, genesis block, DNS seeds, address prefixes |
| `src/consensus/params.h` | Added `fPowAllowPerBlockDifficulty` and `nDifficultyReadjustmentHeight` fields |
| `src/pow.cpp` | Per-block difficulty adjustment logic (QuantumCoin extension) |

### Consensus parameters

| Parameter | Bitcoin | QuantumCoin |
|-----------|---------|-------------|
| Block time | 600s | **60s** |
| Difficulty window | 2016 blocks / 2 weeks | **1440 blocks / 1 day** |
| Mainnet P2P port | 8333 | **9333** |
| Mainnet RPC port | 8332 | **9332** |
| Magic bytes | `0xf9beb4d9` | **`0xf0514321`** |
| Bech32 HRP | `bc1` | **`qc1`** |
| P2PKH prefix | `1` | **`Q`** (byte 86) |

QuantumCoin also enables **per-block difficulty adjustment** (`fPowAllowPerBlockDifficulty = true`) starting from block 1 to prevent chain stalls when miners leave.

## Genesis Block

The genesis block is **not yet fully mined** for production. The current mainnet config uses regtest-like difficulty (`0x207fffff`) for easy CPU mining at first startup.

To mine a proper genesis block:

```bash
cd QuantumCoin/contrib
python3 genesisminer.py $(date +%s) 1d00ffff
```

Then update the three lines in `src/kernel/chainparams.cpp` under `CMainParams()`:

```cpp
genesis = CreateGenesisBlock(TIMESTAMP, NONCE, BITS, 1, 50 * COIN);
consensus.hashGenesisBlock = uint256{"<mined_hash>"};
assert(genesis.hashMerkleRoot == uint256{"<merkle_root>"});
```

See `contrib/GENESIS_MINING.md` for full instructions.

## Genesis Key

- Public key and WIF private key are in `GENESIS_KEY_INFO.txt` and `genesis_privkey.pem`.
- The private key hex (`ecd78b47...`) controls the 50 QTC genesis coinbase reward.
- The public key is hardcoded in `src/kernel/chainparams.cpp`.

## Known Issues

1. **Genesis block not production-ready** — hash/merkle root are placeholders; run `contrib/genesisminer.py` before mainnet deployment.
2. **No live seed nodes** — `vSeeds` in `chainparams.cpp` lists placeholder hostnames (`dnsseed.quantumcoin.io`, etc.) that are not yet operational.
3. **Fixed seeds** — `src/chainparamsseeds.h` is auto-generated; regenerate with `contrib/seeds/generate-seeds.py` when seed nodes are live.
