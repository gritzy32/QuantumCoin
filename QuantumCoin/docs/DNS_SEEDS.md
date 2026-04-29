# QuantumCoin DNS Seeds Configuration

## Current DNS Seeds (Placeholder)

The following DNS seed domains are configured in `src/kernel/chainparams.cpp`:

### Mainnet Seeds
```
dnsseed.quantumcoin.network
seed1.quantumcoin.io
seed2.quantumcoin.io
seed.quantumcoin.pw
```

### Testnet Seeds
```
testnet.dnsseed.quantumcoin.network
testnet.seed1.quantumcoin.io
testnet.seed2.quantumcoin.io
```

## Deployment Guide

### Option 1: Manual Node Connection (Recommended for Testing)

For now, you can connect nodes manually without DNS seeds:

```bash
# On your node, get your IP address
curl ifconfig.me

# On other nodes, connect using:
./quantumcoind -addnode=YOUR_IP:9333
```

### Option 2: Deploy Bitcoin Seeder

To run a proper DNS seed server:

1. **Get a VPS** (DigitalOcean, AWS, etc.) with static IP

2. **Clone the seeder:**
```bash
git clone https://github.com/sipa/bitcoin-seeder.git
cd bitcoin-seeder
```

3. **Configure for QuantumCoin:**

Edit `main.cpp` or create config with:
```c++
const char *DNS_SEEDS[] = {""};  // Disable DNS seeds from other coins
const int DEFAULT_PORT = 9333;
const char *MSG_MAGIC = "\xf0\x51\x43\x21";  // QuantumCoin magic bytes
```

4. **Run the seeder:**
```bash
./bitcoind-seeder -h yourhostname.com -p 9333
```

### Option 3: Use Fixed Seeds for Testing

For testing, add your node's IP directly:

```bash
./quantumcoind -addnode=192.168.1.100:9333 -connect=192.168.1.101:9333
```

## Production Checklist

Before mainnet launch:

- [ ] Register domain: `quantumcoin.network`
- [ ] Setup VPS with static IP
- [ ] Deploy and configure bitcoin-seeder
- [ ] Add NS record pointing to your VPS
- [ ] Test DNS resolution: `dig dnsseed.quantumcoin.network`
- [ ] Update `vSeeds` in `chainparams.cpp` with real domains
- [ ] Add fallback IPs to `vFixedSeeds`

## Quick Test Script

```bash
# Test connection to known node
./quantumcoind -addnode=YOUR_VPS_IP:9333

# Check connected peers
./quantumcoin-cli getpeerinfo

# Check network info
./quantumcoin-cli getnetworkinfo
```

## Security Notes

- DNS seeds should return only QuantumCoin nodes
- Nodes with wrong magic bytes will be filtered automatically
- Monitor your seeder logs for connectivity issues