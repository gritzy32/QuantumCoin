// Copyright (c) 2024 QuantumCoin Developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <bitcoin/chainparams.h>
#include <uint256.h>
#include <hash.h>
#include <script/script.h>
#include <primitives/block.h>
#include <iostream>
#include <chrono>
#include <iomanip>

class GenesisMiner {
public:
    static uint256 MineGenesis(const CChainParams& params, uint32_t start_nonce = 0) {
        const Consensus::Params& consensus = params.GetConsensus();
        
        std::cout << "Mining Genesis Block for " << params.GetCoinName() << std::endl;
        std::cout << "============================================" << std::endl;
        
        uint256 hash;
        uint32_t nonce = start_nonce;
        
        auto start_time = std::chrono::steady_clock::now();
        auto last_update = start_time;
        
        // Get target from powLimit
        arith_uint256 target = UintToArith256(consensus.powLimit);
        
        while (true) {
            // Build a genesis-like block for hashing
            CMutableTransaction txCoinbase;
            txCoinbase.vin.resize(1);
            txCoinbase.vin[0].scriptSig = CScript() << (uint32_t)consensus.nPowTargetSpacing << nonce;
            txCoinbase.vout.resize(1);
            txCoinbase.vout[0].nValue = 50 * COIN;
            
            CBlock genesis;
            genesis.nTime = (uint32_t)std::time(nullptr);
            genesis.nBits = 0x1d00ffff;
            genesis.nNonce = nonce;
            genesis.vtx.push_back(MakeTransactionRef(std::move(txCoinbase)));
            
            // Calculate merkle root
            genesis.hashMerkleRoot = BlockMerkleRoot(genesis);
            
            // Get block hash
            hash = genesis.GetHash();
            
            // Check if hash meets target
            if (UintToArith256(hash) < target) {
                auto end_time = std::chrono::steady_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
                
                std::cout << std::endl;
                std::cout << "============================================" << std::endl;
                std::cout << "GENESIS BLOCK FOUND!" << std::endl;
                std::cout << "============================================" << std::endl;
                std::cout << "Nonce: " << nonce << std::endl;
                std::cout << "Block Hash: " << hash.GetHex() << std::endl;
                std::cout << "Merkle Root: " << genesis.hashMerkleRoot.GetHex() << std::endl;
                std::cout << "Time: " << genesis.nTime << std::endl;
                std::cout << "Bits: 0x" << std::hex << std::setfill('0') << std::setw(8) << genesis.nBits << std::dec << std::endl;
                std::cout << "Duration: " << duration.count() << " ms" << std::endl;
                std::cout << "Hash Rate: " << (nonce * 1000.0 / duration.count()) << " hashes/sec" << std::endl;
                std::cout << std::endl;
                std::cout << "Add to chainparams.cpp:" << std::endl;
                std::cout << "genesis = CreateGenesisBlock(" << genesis.nTime << ", " << nonce 
                          << ", 0x" << std::hex << genesis.nBits << std::dec << ", 1, 50 * COIN);" << std::endl;
                std::cout << "consensus.hashGenesisBlock = uint256{\"" << hash.GetHex() << "\"};" << std::endl;
                std::cout << "assert(genesis.hashMerkleRoot == uint256{\"" << genesis.hashMerkleRoot.GetHex() << "\"});" << std::endl;
                
                break;
            }
            
            nonce++;
            
            // Progress update every second
            auto current_time = std::chrono::steady_clock::now();
            if (current_time - last_update >= std::chrono::seconds(1)) {
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time);
                double rate = (double)nonce * 1000.0 / duration.count();
                double progress = (double)nonce / (double)0xFFFFFFFF * 100.0;
                
                std::cout << "\rNonces: " << std::setw(10) << nonce 
                          << " (" << std::setprecision(4) << progress << "%)"
                          << " | Rate: " << std::setprecision(0) << rate << " h/s"
                          << "          " << std::flush;
                
                last_update = current_time;
            }
        }
        
        return hash;
    }
};

int main(int argc, char* argv[]) {
    // For testing without full Bitcoin initialization
    // This is a simplified version that can be run standalone
    
    std::cout << "QuantumCoin Genesis Block Miner" << std::endl;
    std::cout << "============================================" << std::endl;
    std::cout << "Note: Run the actual quantumcoind with -gen=1 on first startup" << std::endl;
    std::cout << "to mine the genesis block automatically." << std::endl;
    
    return 0;
}