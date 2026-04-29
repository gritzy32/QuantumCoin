#!/usr/bin/env python3
"""
Genesis Block Miner for QuantumCoin

This script mines the genesis block by finding a nonce that produces
a hash lower than the target difficulty.

Usage:
    python3 genesisminer.py [timestamp] [bits]

Example:
    python3 genesisminer.py 1714152000 1d00ffff
"""

import hashlib
import struct
import time
import sys
from typing import Optional, Tuple

def sha256d(data: bytes) -> bytes:
    """Double SHA256 hash (hash256)"""
    return hashlib.sha256(hashlib.sha256(data).digest()).digest()

def reverse_hash(h: bytes) -> str:
    """Convert little-endian hash to big-endian hex string"""
    return h[::-1].hex()

def hash_to_hex(h: bytes) -> str:
    """Convert hash to hex string (already little-endian for block hashes)"""
    return h.hex()

def calculate_merkle_root(tx_hashes: list) -> bytes:
    """Calculate merkle root from transaction hashes"""
    if not tx_hashes:
        return bytes(32)
    
    # Convert to bytes if hex strings provided
    hashes = []
    for h in tx_hashes:
        if isinstance(h, str):
            # Reverse hex string to get little-endian bytes
            hashes.append(bytes.fromhex(h)[::-1])
        else:
            hashes.append(h)
    
    while len(hashes) > 1:
        # If odd number, duplicate the last hash
        if len(hashes) % 2 != 0:
            hashes.append(hashes[-1])
        
        new_hashes = []
        for i in range(0, len(hashes), 2):
            combined = hashes[i] + hashes[i + 1]
            new_hashes.append(sha256d(combined))
        hashes = new_hashes
    
    return hashes[0]

def create_coinbase_tx(genesis_output_script: bytes, timestamp: int, nonce: int, genesis_reward: int) -> bytes:
    """Create a genesis coinbase transaction"""
    # Serialize the coinbase transaction
    
    # Version
    tx = struct.pack('<i', 1)
    
    # Number of inputs (1 for coinbase)
    tx += varint(1)
    
    # Input: previous tx (null for coinbase)
    tx += bytes(32)  # 32 bytes of zeros
    tx += struct.pack('<I', 0xFFFFFFFF)  # output index (max = coinbase)
    
    # ScriptSig (coinbase data)
    # The scriptSig contains the timestamp and arbitrary data
    script_sig = create_coinbase_script_sig(timestamp, nonce)
    tx += varint(len(script_sig))
    tx += script_sig
    
    # Sequence
    tx += struct.pack('<I', 0xFFFFFFFF)
    
    # Number of outputs
    tx += varint(1)
    
    # Output: value (in satoshis)
    tx += struct.pack('<q', genesis_reward)
    
    # ScriptPubKey
    script_pubkey = genesis_output_script
    tx += varint(len(script_pubkey))
    tx += script_pubkey
    
    # Locktime
    tx += struct.pack('<I', 0)
    
    return tx

def create_coinbase_script_sig(timestamp: int, nonce: int) -> bytes:
    """Create the coinbase scriptSig"""
    # This contains arbitrary data - typically includes timestamp and extra nonce
    data = struct.pack('<I', timestamp)  # timestamp
    data += struct.pack('<I', nonce)  # nonce
    
    # Add some extra data to make it unique
    # The first bytes typically follow a specific format
    return data

def varint(n: int) -> bytes:
    """Encode integer as varint"""
    if n < 0xfd:
        return bytes([n])
    elif n < 0x10000:
        return bytes([0xfd]) + struct.pack('<H', n)
    elif n < 0x100000000:
        return bytes([0xfe]) + struct.pack('<I', n)
    else:
        return bytes([0xff]) + struct.pack('<Q', n)

def mine_genesis_block(
    timestamp: int,
    bits: int,
    genesis_output_script: bytes,
    genesis_reward: int = 50 * 100_000_000,  # 50 coins in satoshis
    max_nonces: int = 4_294_967_295
) -> Optional[Tuple[int, str, str]]:
    """
    Mine the genesis block.
    
    Returns:
        Tuple of (nonce, block_hash, merkle_root) if found, None otherwise
    """
    # Calculate target from bits
    exp = bits >> 24
    coeff = bits & 0x007fffff
    target = coeff << (8 * (exp - 3))
    
    # Genesis block parameters
    version = 1
    prev_block = bytes(32)  # Zero hash
    
    print(f"Mining Genesis Block for QuantumCoin")
    print(f"=" * 60)
    print(f"Timestamp: {timestamp} ({time.strftime('%Y-%m-%d %H:%M:%S', time.gmtime(timestamp))})")
    print(f"Bits: 0x{bits:08x}")
    print(f"Target: {target:064x}")
    print(f"Genesis Reward: {genesis_reward:,} satoshis ({genesis_reward/100_000_000:.8f} QTC)")
    print()
    
    start_time = time.time()
    last_progress = start_time
    
    for nonce in range(max_nonces):
        # Create coinbase transaction
        coinbase_tx = create_coinbase_tx(genesis_output_script, timestamp, nonce, genesis_reward)
        coinbase_hash = sha256d(coinbase_tx)
        
        # Calculate merkle root (only one transaction for genesis)
        merkle_root = coinbase_hash
        
        # Build block header
        header = struct.pack('<I', version)  # version
        header += prev_block  # previous block hash (32 bytes)
        header += merkle_root  # merkle root (32 bytes)
        header += struct.pack('<III', timestamp, bits, nonce)  # timestamp, bits, nonce
        
        # Calculate block hash
        block_hash = sha256d(header)
        
        # Check if hash is below target
        hash_int = int.from_bytes(block_hash, 'little')
        
        if hash_int < target:
            elapsed = time.time() - start_time
            print(f"\n{'=' * 60}")
            print(f"GENESIS BLOCK FOUND!")
            print(f"{'=' * 60}")
            print(f"Nonce: {nonce}")
            print(f"Block Hash: {reverse_hash(block_hash)}")
            print(f"Merkle Root: {reverse_hash(merkle_root)}")
            print(f"Coinbase Tx: {reverse_hash(coinbase_hash)}")
            print(f"Time elapsed: {elapsed:.2f} seconds")
            print(f"Hash rate: {nonce/elapsed:,.0f} hashes/second")
            print()
            print("Add these values to src/kernel/chainparams.cpp:")
            print(f"  genesis = CreateGenesisBlock({timestamp}, {nonce}, 0x{bits:08x}, 1, 50 * COIN);")
            print(f'  consensus.hashGenesisBlock = uint256{{"{reverse_hash(block_hash)}"}};')
            print(f'  assert(genesis.hashMerkleRoot == uint256{{"{reverse_hash(merkle_root)}"}});')
            
            return nonce, reverse_hash(block_hash), reverse_hash(merkle_root)
        
        # Progress update every 10 seconds
        current_time = time.time()
        if current_time - last_progress >= 10:
            elapsed = current_time - start_time
            rate = nonce / elapsed if elapsed > 0 else 0
            print(f"Progress: {nonce:,} nonces ({nonce/max_nonces*100:.4f}%) - {rate:,.0f} h/s")
            last_progress = current_time
    
    print(f"Failed to find valid nonce after {max_nonces:,} attempts")
    return None

def main():
    # QuantumCoin genesis parameters
    TIMESTAMP = int(time.time())
    BITS = 0x1d00ffff  # Same difficulty as Bitcoin mainnet
    
    # Parse command line arguments
    if len(sys.argv) >= 2:
        TIMESTAMP = int(sys.argv[1])
    if len(sys.argv) >= 3:
        BITS = int(sys.argv[2], 16)
    
    # Genesis output script (P2PK script)
    # This is the script that the genesis coinbase rewards go to
    genesis_pubkey = bytes.fromhex(
        "04678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5f"
    )
    genesis_output_script = genesis_pubkey + bytes([0xac])  # OP_CHECKSIG
    
    result = mine_genesis_block(TIMESTAMP, BITS, genesis_output_script)
    
    if result is None:
        print("\nConsider using a faster method or C++ implementation for production use.")
        print("This Python script is suitable for testnet with lower difficulty.")

if __name__ == "__main__":
    main()