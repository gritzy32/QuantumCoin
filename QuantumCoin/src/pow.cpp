// Copyright (c) 2024 QuantumCoin Developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <pow.h>

#include <arith_uint256.h>
#include <chain.h>
#include <primitives/block.h>
#include <uint256.h>
#include <util/check.h>
#include <util/log.h>

unsigned int GetNextWorkRequired(const CBlockIndex* pindexLast, const CBlockHeader *pblock, const Consensus::Params& params)
{
    assert(pindexLast != nullptr);
    unsigned int nProofOfWorkLimit = UintToArith256(params.powLimit).GetCompact();

    LogInfo("GetNextWorkRequired: called with height=%d, fPowAllowPerBlockDifficulty=%d\n", 
        pindexLast->nHeight, params.fPowAllowPerBlockDifficulty);

    // QuantumCoin: Use per-block difficulty adjustment (DigiShield-like)
    // This prevents the "stuck chain" problem when few miners are on the network
    if (params.fPowAllowPerBlockDifficulty) {
        return CalculatePerBlockDifficulty(pindexLast, params);
    }

    // Standard Bitcoin-style difficulty adjustment every N blocks
    // Only change once per difficulty adjustment interval
    if ((pindexLast->nHeight+1) % params.DifficultyAdjustmentInterval() != 0)
    {
        if (params.fPowAllowMinDifficultyBlocks)
        {
            // Special difficulty rule for testnet:
            // If the new block's timestamp is more than 2* 10 minutes
            // then it MUST be a min-difficulty block.
            if (pblock->GetBlockTime() > pindexLast->GetBlockTime() + params.nPowTargetSpacing*2)
                return nProofOfWorkLimit;
            else
            {
                // Return the last non-special-min-difficulty-rules-block
                const CBlockIndex* pindex = pindexLast;
                while (pindex->pprev && pindex->nHeight % params.DifficultyAdjustmentInterval() != 0 && pindex->nBits == nProofOfWorkLimit)
                    pindex = pindex->pprev;
                return pindex->nBits;
            }
        }
        return pindexLast->nBits;
    }

    // Go back by what we want to be 14 days worth of blocks
    int nHeightFirst = pindexLast->nHeight - (params.DifficultyAdjustmentInterval()-1);
    assert(nHeightFirst >= 0);
    const CBlockIndex* pindexFirst = pindexLast->GetAncestor(nHeightFirst);
    assert(pindexFirst);

    return CalculateNextWorkRequired(pindexLast, pindexFirst->GetBlockTime(), params);
}

// QuantumCoin: Per-block difficulty adjustment (DigiShield-inspired)
// This algorithm adjusts difficulty after EVERY block, not just every 2016 blocks
// This prevents the "stuck chain" problem when mining power suddenly leaves
unsigned int CalculatePerBlockDifficulty(const CBlockIndex* pindexLast, const Consensus::Params& params)
{
    // Don't adjust for the first few blocks
    if (pindexLast->nHeight < params.nDifficultyReadjustmentHeight) {
        LogInfo("PerBlockDifficulty: height=%d, below threshold=%d, using nBits=%08x\n", 
            pindexLast->nHeight, params.nDifficultyReadjustmentHeight, pindexLast->nBits);
        return pindexLast->nBits;
    }

    const CBlockIndex* pindexPrev = pindexLast;
    
    // Get the block from N blocks ago for averaging
    static const int64_t N = 6; // Average over last 6 blocks (10 minutes for 1-min blocks)
    
    if (pindexLast->nHeight < N) {
        return UintToArith256(params.powLimit).GetCompact();
    }
    
    const CBlockIndex* blockArray[N];
    for (int i = 0; i < N; i++) {
        blockArray[i] = pindexPrev;
        pindexPrev = pindexPrev->pprev;
    }
    
    // Calculate the timestamps
    int64_t actual_time = blockArray[0]->GetBlockTime();
    int64_t older_time = blockArray[N-1]->GetBlockTime();
    int64_t time_diff = actual_time - older_time;
    
    // Limit the time difference to prevent extreme adjustments
    // Target time for N blocks = N * nPowTargetSpacing
    int64_t target_time = N * params.nPowTargetSpacing;
    
    // Cap the adjustment to max 50% increase or decrease per block
    if (time_diff < target_time / 4) {
        time_diff = target_time / 4;
    } else if (time_diff > target_time * 4) {
        time_diff = target_time * 4;
    }
    
    // Calculate the new target
    arith_uint256 bnNew;
    bnNew.SetCompact(blockArray[N-1]->nBits);
    
    // Work = Difficulty * Time / Target Time
    bnNew *= time_diff;
    bnNew /= target_time;
    
    // Enforce pow limit
    const arith_uint256 bnPowLimit = UintToArith256(params.powLimit);
    if (bnNew > bnPowLimit) {
        bnNew = bnPowLimit;
    }
    
    LogInfo("PerBlockDifficulty: height=%d, actual_time=%ld, older_time=%ld, time_diff=%ld, target_time=%ld, old_bits=%08x, new_bits=%08x\n",
        pindexLast->nHeight, actual_time, older_time, time_diff, target_time, blockArray[N-1]->nBits, bnNew.GetCompact());
    
    return bnNew.GetCompact();
}

unsigned int CalculateNextWorkRequired(const CBlockIndex* pindexLast, int64_t nFirstBlockTime, const Consensus::Params& params)
{
    if (params.fPowNoRetargeting)
        return pindexLast->nBits;

    // Limit adjustment step
    int64_t nActualTimespan = pindexLast->GetBlockTime() - nFirstBlockTime;
    if (nActualTimespan < params.nPowTargetTimespan/4)
        nActualTimespan = params.nPowTargetTimespan/4;
    if (nActualTimespan > params.nPowTargetTimespan*4)
        nActualTimespan = params.nPowTargetTimespan*4;

    // Retarget
    const arith_uint256 bnPowLimit = UintToArith256(params.powLimit);
    arith_uint256 bnNew;

    // Special difficulty rule for Testnet4
    if (params.enforce_BIP94) {
        // Here we use the first block of the difficulty period. This way
        // the real difficulty is always preserved in the first block as
        // it is not allowed to use the min-difficulty exception.
        int nHeightFirst = pindexLast->nHeight - (params.DifficultyAdjustmentInterval()-1);
        const CBlockIndex* pindexFirst = pindexLast->GetAncestor(nHeightFirst);
        bnNew.SetCompact(pindexFirst->nBits);
    } else {
        bnNew.SetCompact(pindexLast->nBits);
    }

    bnNew *= nActualTimespan;
    bnNew /= params.nPowTargetTimespan;

    if (bnNew > bnPowLimit)
        bnNew = bnPowLimit;

    return bnNew.GetCompact();
}

// Check that on difficulty adjustments, the new difficulty does not increase
// or decrease beyond the permitted limits.
bool PermittedDifficultyTransition(const Consensus::Params& params, int64_t height, uint32_t old_nbits, uint32_t new_nbits)
{
    if (params.fPowAllowMinDifficultyBlocks) return true;
    if (params.fPowAllowPerBlockDifficulty) return true; // Per-block difficulty always permitted

    if (height % params.DifficultyAdjustmentInterval() == 0) {
        int64_t smallest_timespan = params.nPowTargetTimespan/4;
        int64_t largest_timespan = params.nPowTargetTimespan*4;

        const arith_uint256 pow_limit = UintToArith256(params.powLimit);
        arith_uint256 observed_new_target;
        observed_new_target.SetCompact(new_nbits);

        // Calculate the largest difficulty value possible:
        arith_uint256 largest_difficulty_target;
        largest_difficulty_target.SetCompact(old_nbits);
        largest_difficulty_target *= largest_timespan;
        largest_difficulty_target /= params.nPowTargetTimespan;

        if (largest_difficulty_target > pow_limit) {
            largest_difficulty_target = pow_limit;
        }

        // Round and then compare this new calculated value to what is
        // observed.
        arith_uint256 maximum_new_target;
        maximum_new_target.SetCompact(largest_difficulty_target.GetCompact());
        if (maximum_new_target < observed_new_target) return false;

        // Calculate the smallest difficulty value possible:
        arith_uint256 smallest_difficulty_target;
        smallest_difficulty_target.SetCompact(old_nbits);
        smallest_difficulty_target *= smallest_timespan;
        smallest_difficulty_target /= params.nPowTargetTimespan;

        if (smallest_difficulty_target > pow_limit) {
            smallest_difficulty_target = pow_limit;
        }

        // Round and then compare this new calculated value to what is
        // observed.
        arith_uint256 minimum_new_target;
        minimum_new_target.SetCompact(smallest_difficulty_target.GetCompact());
        if (minimum_new_target > observed_new_target) return false;
    } else if (old_nbits != new_nbits) {
        return false;
    }
    return true;
}

// Bypasses the actual proof of work check during fuzz testing with a simplified validation checking whether
// the most significant bit of the last byte of the hash is set.
bool CheckProofOfWork(uint256 hash, unsigned int nBits, const Consensus::Params& params)
{
    if (EnableFuzzDeterminism()) return (hash.data()[31] & 0x80) == 0;
    return CheckProofOfWorkImpl(hash, nBits, params);
}

std::optional<arith_uint256> DeriveTarget(unsigned int nBits, const uint256 pow_limit)
{
    bool fNegative;
    bool fOverflow;
    arith_uint256 bnTarget;

    bnTarget.SetCompact(nBits, &fNegative, &fOverflow);

    // Check range
    if (fNegative || bnTarget == 0 || fOverflow)
        return {};

    // If pow_limit is empty (genesis block), skip the limit check
    if (pow_limit != uint256{}) {
        if (bnTarget > UintToArith256(pow_limit))
            return {};
    }

    return bnTarget;
}

bool CheckProofOfWorkImpl(uint256 hash, unsigned int nBits, const Consensus::Params& params)
{
    auto bnTarget{DeriveTarget(nBits, params.powLimit)};
    if (!bnTarget) return false;

    // Check proof of work matches claimed amount
    if (UintToArith256(hash) > bnTarget)
        return false;

    return true;
}