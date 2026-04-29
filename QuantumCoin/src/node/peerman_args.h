// Copyright (c) 2023-present The QuantumCoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or https://opensource.org/license/mit.

#ifndef QUANTUMCOIN_NODE_PEERMAN_ARGS_H
#define QUANTUMCOIN_NODE_PEERMAN_ARGS_H

#include <net_processing.h>

class ArgsManager;

namespace node {
void ApplyArgsManOptions(const ArgsManager& argsman, PeerManager::Options& options);
} // namespace node

#endif // QUANTUMCOIN_NODE_PEERMAN_ARGS_H
