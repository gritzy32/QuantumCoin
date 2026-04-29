// Copyright (c) 2023 QuantumCoin Developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "nontrivial-threadlocal.h"

#include <clang-tidy/ClangTidyModule.h>

class QuantumCoinModule final : public clang::tidy::ClangTidyModule
{
public:
    void addCheckFactories(clang::tidy::ClangTidyCheckFactories& CheckFactories) override
    {
        CheckFactories.registerCheck<quantumcoin::NonTrivialThreadLocal>("quantumcoin-nontrivial-threadlocal");
    }
};

static clang::tidy::ClangTidyModuleRegistry::Add<QuantumCoinModule>
    X("quantumcoin-module", "Adds quantumcoin checks.");

volatile int QuantumCoinModuleAnchorSource = 0;
