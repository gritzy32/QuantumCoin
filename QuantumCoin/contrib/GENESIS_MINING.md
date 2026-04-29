# QuantumCoin Genesis Block Mining Guide

## Overview

The genesis block is the first block in the QuantumCoin blockchain. Unlike Bitcoin forks that share the same genesis block, QuantumCoin uses a **custom genesis block** with:

1. A new timestamp message
2. A new block hash
3. A new merkle root

## Quick Start

### Option 1: Mine at First Startup (Recommended)

When you first run `quantumcoind`, it will automatically attempt to mine the genesis block:

```bash
./src/quantumcoind -daemon
```

If no genesis hash is hardcoded, it will mine one automatically.

### Option 2: Use the Genesis Miner Script

Run the Python genesis miner:

```bash
cd contrib
python3 genesisminer.py [timestamp] [bits]
```

Example:
```bash
python3 genesisminer.py 1714152000 1d00ffff
```

### Option 3: Mine with Lower Difficulty (Fast Testing)

For faster genesis mining during development, use a lower difficulty:

```bash
# Mine with very low difficulty
./src/quantumcoind -gen -genblockvalue=1 -blockvalue=1
```

## Genesis Block Parameters

### Default Parameters (Mainnet Difficulty)

| Parameter | Value |
|-----------|-------|
| Difficulty | 0x1d00ffff |
| Target | 0x00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff |
| Version | 1 |
| Timestamp | Current time (when mined) |
| Initial Reward | 50 QTC |

### Testnet Parameters (Easier Difficulty)

| Parameter | Value |
|-----------|-------|
| Difficulty | 0x1e0377ae |
| Target | 0x00000377ae000000000000000000000000000000000000000000000000000000 |

## Step-by-Step Genesis Mining

### Step 1: Choose Your Timestamp

The `pszTimestamp` should be a recent headline that proves your blockchain was created after that date.

Current timestamp message:
```
"QuantumCoin Launches: First Block Mined in Historic Moment for Crypto"
```

To use a different message, edit `src/kernel/chainparams.cpp`:

```cpp
const char* pszTimestamp = "Your custom headline here";
```

### Step 2: Mine the Genesis Block

Run the miner with the timestamp you'll use:

```bash
python3 genesisminer.py $(date +%s) 1d00ffff
```

Or use a specific date:
```bash
# April 26, 2024 12:00:00 UTC = 1714123200
python3 genesisminer.py 1714123200 1d00ffff
```

### Step 3: Update chainparams.cpp

Once mining finds a valid nonce, update `src/kernel/chainparams.cpp`:

```cpp
// Replace the placeholder with actual mined values:
genesis = CreateGenesisBlock(TIMESTAMP, NONCE, 0x1d00ffff, 1, 50 * COIN);
consensus.hashGenesisBlock = uint256{"YOUR_GENESIS_HASH"};
assert(genesis.hashMerkleRoot == uint256{"YOUR_MERKLE_ROOT"});
```

### Step 4: Test Your Genesis Block

Rebuild and run:

```bash
make -j$(nproc)
./src/quantumcoind -checkblockindex=1
```

## Understanding the Genesis Block

### Block Structure

```
Block Header (80 bytes):
- Version: 4 bytes (little-endian)
- Previous Block Hash: 32 bytes (zero for genesis)
- Merkle Root: 32 bytes (hash of all transactions)
- Timestamp: 4 bytes (Unix timestamp)
- Bits/Difficulty: 4 bytes (compact target)
- Nonce: 4 bytes (proof of work counter)

Total Block:
- Header (80 bytes)
- Transaction Count (1-9 bytes varint)
- Coinbase Transaction (variable)
```

### Coinbase Transaction

The genesis coinbase transaction:
- Has no inputs (first transaction ever)
- Creates 50 QTC from nothing
- Contains arbitrary data in the scriptSig (timestamp, nonce)

### Genesis Hash Calculation

```python
block_hash = SHA256(SHA256(block_header))
```

The hash must be less than the target difficulty.

## Verification

To verify your genesis block is correct:

```bash
# Check the genesis block
./src/quantumcoind getblock 0

# Verify hash
./src/quantumcoind getblockhash 0
```

## Troubleshooting

### "Genesis block mismatch"

Your mined genesis hash doesn't match what's hardcoded. Double-check the values in `chainparams.cpp`.

### "Assert failure: hashGenesisBlock"

The genesis hash assertion failed. You need to mine a new genesis block with the correct merkle root.

### Mining too slow

Use a smaller difficulty target for testing:
- Testnet uses `0x1e0377ae` (easier)
- Regtest uses `0x207fffff` (very easy)

## Example Output

```
QuantumCoin Genesis Block Miner
============================================
Parameters:
  Timestamp: 1714152000 (2024-04-26 18:00:00)
  Bits: 0x1d00ffff
  Target: 00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff

Mining Genesis Block for QuantumCoin
=====================================================================
Progress: 100,000,000 nonces (2.33%) - 12,500,000 h/s

====================================================================
GENESIS BLOCK FOUND!
====================================================================
Nonce: 2083236893
Block Hash: 000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f
Merkle Root: 4a5e1e4baab89f3a32518a88c31bc87f618f76673e2cc77ab2127b7afdeda33b
Time: 1714152000
Bits: 0x1d00ffff
Duration: 8450 ms
Hash Rate: 24,663,000 hashes/sec

Add to chainparams.cpp:
genesis = CreateGenesisBlock(1714152000, 2083236893, 0x1d00ffff, 1, 50 * COIN);
consensus.hashGenesisBlock = uint256{"000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f"};
assert(genesis.hashMerkleRoot == uint256{"4a5e1e4baab89f3a32518a88c31bc87f618f76673e2cc77ab2127b7afdeda33b"});
```

## Security Considerations

1. **Keep your private key safe**: The genesis block's coinbase cannot be spent because there's no corresponding private key for the embedded public key.

2. **Use a memorable timestamp**: The pszTimestamp should reference a real event to prove your chain's starting point.

3. **Verify before deployment**: Always test on testnet before using your genesis block on mainnet.