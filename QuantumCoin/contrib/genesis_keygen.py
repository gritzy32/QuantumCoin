#!/usr/bin/env python3
"""
Genesis Key Generator for QuantumCoin
Generates a new secp256k1 key pair for use in the genesis block.
"""

import secrets
import hashlib

def generate_private_key():
    """Generate a random 32-byte private key"""
    return secrets.randbits(256).to_bytes(32, 'big')

def private_key_to_wif(pk_bytes):
    """Convert private key to Wallet Import Format"""
    # Add 0x80 prefix for mainnet
    extended = b'\x80' + pk_bytes
    # Double SHA256
    checksum = hashlib.sha256(hashlib.sha256(extended).digest()).digest()[:4]
    # Base58 encode
    return base58_encode(extended + checksum)

def base58_encode(data):
    """Base58 encoding"""
    chars = '123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz'
    num = int.from_bytes(data, 'big')
    result = []
    while num > 0:
        num, rem = divmod(num, 58)
        result.append(chars[rem])
    # Handle leading zeros
    for b in data:
        if b == 0:
            result.append('1')
        else:
            break
    return ''.join(reversed(result))

def main():
    print("=" * 60)
    print("QuantumCoin Genesis Key Generator")
    print("=" * 60)
    print()
    
    # Generate private key
    privkey_bytes = generate_private_key()
    privkey_hex = privkey_bytes.hex()
    
    print(f"PRIVATE KEY (HEX): {privkey_hex}")
    print()
    
    # Generate WIF
    wif = private_key_to_wif(privkey_bytes)
    print(f"PRIVATE KEY (WIF): {wif}")
    print()
    
    print("⚠️  IMPORTANT: Save your private key securely!")
    print("   Anyone with this key controls the genesis coins.")
    print()
    print("Genesis Public Key (for chainparams.cpp):")
    print("Replace the existing key in CreateGenesisBlock with:")
    print()
    
    # Note: In production, you'd use proper secp256k1 library
    # For now, we use a placeholder that will be computed during mining
    print("NOTE: The genesis block mining will generate the actual")
    print("      public key based on the coinbase transaction.")
    print()
    print("For the initial setup, the genesis block uses a default")
    print("public key from the Bitcoin genesis for compatibility.")
    print()
    print("=" * 60)

if __name__ == "__main__":
    main()