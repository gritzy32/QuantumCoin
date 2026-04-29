# QuantumCoin - Specification Document

## Project Overview
**Project Name:** QuantumCoin  
**Project Type:** Custom Cryptocurrency  
**Core Functionality:** A blockchain-based cryptocurrency with proof-of-work consensus, transaction handling, and wallet management  
**Target Users:** Developers learning cryptocurrency concepts, crypto enthusiasts

---

## Technical Stack
- **Language:** Python 3.10+
- **Dependencies:** 
  - `cryptography` - Digital signatures, hashing
  - `ecdsa` - ECDSA key pairs
  - `leveldb` or `plyvel` - Blockchain storage
  - `Flask` - REST API for node communication
  - `requests` - P2P communication
  - `pytest` - Testing

---

## Core Features (Priority Order)

### Phase 1: Core Blockchain Infrastructure
1. **Block Structure**
   - Index (block height)
   - Timestamp
   - Transactions (Merkle root)
   - Previous hash
   - Nonce (for mining)
   - Difficulty target
   - Hash (SHA-256)

2. **Blockchain Class**
   - Chain storage (LevelDB)
   - Genesis block creation
   - Block validation
   - Chain consensus (longest valid chain)

3. **Transaction Structure**
   - Inputs (UTXO references)
   - Outputs (recipient + amount)
   - Signature
   - Transaction hash

4. **UTXO Model (Unspent Transaction Outputs)**
   - Track unspent outputs
   - Validate transaction inputs reference valid UTXOs
   - Update UTXO set after each block

### Phase 2: Mining & Consensus
1. **Proof of Work**
   - SHA-256 based mining
   - Difficulty adjustment (target block time: 10 minutes)
   - Nonce searching

2. **Mining Reward**
   - Miner receives coins for successfully mining a block
   - Reward halving (every 210,000 blocks)
   - Initial reward: 50 QC

### Phase 3: Wallet System
1. **Key Management**
   - ECDSA key pairs (secp256k1 curve)
   - Public key hashing for addresses
   - Private key encryption (optional)

2. **Wallet Class**
   - Generate new key pairs
   - Derive addresses from public keys
   - Sign transactions
   - Balance calculation

3. **Address Format**
   - Base58Check encoding
   - Prefix: "QC" for mainnet

### Phase 4: Network & API
1. **P2P Network**
   - Node discovery (seed nodes)
   - Block broadcasting
   - Transaction broadcasting
   - Chain synchronization

2. **REST API**
   - `GET /block/{height}` - Get block by height
   - `GET /block/{hash}` - Get block by hash
   - `GET /transaction/{txid}` - Get transaction
   - `GET /address/{address}` - Get address info
   - `POST /transaction` - Submit transaction
   - `GET / blockchain /info` - Blockchain statistics
   - `POST /mine` - Mine a block (for testing)

3. **JSON-RPC Interface**
   - `getbalance` - Get wallet balance
   - `sendtoaddress` - Send coins
   - `getnewaddress` - Generate new address
   - `listtransactions` - Transaction history

### Phase 5: Security & Validation
1. **Signature Verification**
   - ECDSA signature validation
   - Prevent double-spending
   - Transaction validation rules

2. **Chain Validation**
   - Block hash verification
   - Merkle proof verification
   - Difficulty adjustment validation
   - Transaction finality (confirmations)

---

## File Structure
```
quantumcoin/
├── SPEC.md
├── requirements.txt
├── quantumcoin/
│   ├── __init__.py
│   ├── blockchain.py       # Core blockchain logic
│   ├── block.py            # Block class
│   ├── transaction.py      # Transaction class
│   ├── wallet.py           # Wallet functionality
│   ├── mining.py           # Mining/PoW
│   ├── merkle.py           # Merkle tree implementation
│   ├── network.py          # P2P networking
│   ├── api.py              # REST API
│   ├── database.py         # LevelDB interface
│   ├── consensus.py        # Consensus rules
│   └── utils.py            # Utility functions
├── tests/
│   ├── __init__.py
│   ├── test_blockchain.py
│   ├── test_transaction.py
│   ├── test_wallet.py
│   └── test_mining.py
├── wallet_cli.py           # CLI wallet tool
├── node_cli.py             # CLI node tool
├── config.py               # Configuration
└── README.md
```

---

## Block Data Model
```python
Block:
  index: int                      # Block height
  timestamp: int                  # Unix timestamp
  transactions: List[Transaction] # Transactions in block
  previous_hash: str               # Hash of previous block
  difficulty_target: int          # Bits (difficulty)
  nonce: int                      # PoW nonce
  hash: str                       # Current block hash
  merkle_root: str                # Merkle tree root
```

## Transaction Data Model
```python
Transaction:
  version: int
  inputs: List[TxInput]
  outputs: List[TxOutput]
  locktime: int
  hash: str

TxInput:
  txid: str          # Previous transaction hash
  vout: int          # Output index
  script_sig: str    # Unlocking script
  sequence: int

TxOutput:
  value: int         # Amount in smallest unit (satoshis)
  script_pubkey: str # Locking script
```

## Consensus Rules
1. Genesis block is hardcoded
2. Block hash must meet difficulty target
3. Previous block hash must match
4. All transactions must be valid
5. Coinbase transaction must have correct reward
6. No double-spending allowed
7. Difficulty adjusts every 2016 blocks

---

## Initial Parameters
- **Block Time:** 10 minutes (600 seconds)
- **Initial Reward:** 50 QC
- **Reward Halving:** Every 210,000 blocks
- **Max Supply:** 21,000,000 QC
- **Difficulty Adjustment:** Every 2016 blocks
- **Confirmation Required:** 6 blocks

---

## API Endpoints

### Blockchain
- `GET /api/v1/block/height/<int:height>` - Get block by height
- `GET /api/v1/block/hash/<hash>` - Get block by hash
- `GET /api/v1/block/latest` - Get latest block
- `GET /api/v1/blockchain/info` - Blockchain stats

### Transactions
- `GET /api/v1/transaction/<txid>` - Get transaction
- `POST /api/v1/transaction` - Broadcast transaction
- `GET /api/v1/transaction/pending` - Get pending transactions

### Address
- `GET /api/v1/address/<address>` - Address info & UTXOs
- `GET /api/v1/address/<address>/transactions` - Address transactions

### Mining
- `POST /api/v1/mine` - Submit block for mining (for testing)
- `GET /api/v1/mine/status` - Mining status

### Wallet (RPC)
- `POST /api/v1/wallet/rpc` - JSON-RPC wallet commands

---

## Testing Strategy
1. Unit tests for each module
2. Integration tests for blockchain flow
3. Testnet mode for development
4. Genesis block with test coins

---

## Implementation Priority
1. ✅ Core data structures (Block, Transaction)
2. ✅ Blockchain class with basic operations
3. ✅ Merkle tree implementation
4. ✅ Proof of Work / Mining
5. ✅ UTXO management
6. ✅ Wallet generation and signing
7. ✅ Transaction validation
8. ✅ REST API
9. ✅ P2P networking
10. ✅ Chain synchronization