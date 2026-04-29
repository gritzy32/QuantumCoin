# Libraries

| Name                     | Description |
|--------------------------|-------------|
| *libquantumcoin_cli*         | RPC client functionality used by *quantumcoin-cli* executable |
| *libquantumcoin_common*      | Home for common functionality shared by different executables and libraries. Similar to *libquantumcoin_util*, but higher-level (see [Dependencies](#dependencies)). |
| *libquantumcoin_consensus*   | Consensus functionality used by *libquantumcoin_node* and *libquantumcoin_wallet*. |
| *libquantumcoin_crypto*      | Hardware-optimized functions for data encryption, hashing, message authentication, and key derivation. |
| *libquantumcoin_kernel*      | Consensus engine and support library used for validation by *libquantumcoin_node*. |
| *libquantumcoinqt*           | GUI functionality used by *quantumcoin-qt* and *quantumcoin-gui* executables. |
| *libquantumcoin_ipc*         | IPC functionality used by *quantumcoin-node* and *quantumcoin-gui* executables to communicate when [`-DENABLE_IPC=ON`](multiprocess.md) is used. |
| *libquantumcoin_node*        | P2P and RPC server functionality used by *quantumcoind* and *quantumcoin-qt* executables. |
| *libquantumcoin_util*        | Home for common functionality shared by different executables and libraries. Similar to *libquantumcoin_common*, but lower-level (see [Dependencies](#dependencies)). |
| *libquantumcoin_wallet*      | Wallet functionality used by *quantumcoind* and *quantumcoin-wallet* executables. |
| *libquantumcoin_wallet_tool* | Lower-level wallet functionality used by *quantumcoin-wallet* executable. |
| *libquantumcoin_zmq*         | [ZeroMQ](../zmq.md) functionality used by *quantumcoind* and *quantumcoin-qt* executables. |

## Conventions

- Most libraries are internal libraries and have APIs which are completely unstable! There are few or no restrictions on backwards compatibility or rules about external dependencies. An exception is *libquantumcoin_kernel*, which, at some future point, will have a documented external interface.

- Generally each library should have a corresponding source directory and namespace. Source code organization is a work in progress, so it is true that some namespaces are applied inconsistently, and if you look at [`add_library(quantumcoin_* ...)`](../../src/CMakeLists.txt) lists you can see that many libraries pull in files from outside their source directory. But when working with libraries, it is good to follow a consistent pattern like:

  - *libquantumcoin_node* code lives in `src/node/` in the `node::` namespace
  - *libquantumcoin_wallet* code lives in `src/wallet/` in the `wallet::` namespace
  - *libquantumcoin_ipc* code lives in `src/ipc/` in the `ipc::` namespace
  - *libquantumcoin_util* code lives in `src/util/` in the `util::` namespace
  - *libquantumcoin_consensus* code lives in `src/consensus/` in the `Consensus::` namespace

## Dependencies

- Libraries should minimize what other libraries they depend on, and only reference symbols following the arrows shown in the dependency graph below:

<table><tr><td>

```mermaid

%%{ init : { "flowchart" : { "curve" : "basis" }}}%%

graph TD;

quantumcoin-cli[quantumcoin-cli]-->libquantumcoin_cli;

quantumcoind[quantumcoind]-->libquantumcoin_node;
quantumcoind[quantumcoind]-->libquantumcoin_wallet;

quantumcoin-qt[quantumcoin-qt]-->libquantumcoin_node;
quantumcoin-qt[quantumcoin-qt]-->libquantumcoinqt;
quantumcoin-qt[quantumcoin-qt]-->libquantumcoin_wallet;

quantumcoin-wallet[quantumcoin-wallet]-->libquantumcoin_wallet;
quantumcoin-wallet[quantumcoin-wallet]-->libquantumcoin_wallet_tool;

libquantumcoin_cli-->libquantumcoin_util;
libquantumcoin_cli-->libquantumcoin_common;

libquantumcoin_consensus-->libquantumcoin_crypto;

libquantumcoin_common-->libquantumcoin_consensus;
libquantumcoin_common-->libquantumcoin_crypto;
libquantumcoin_common-->libquantumcoin_util;

libquantumcoin_kernel-->libquantumcoin_consensus;
libquantumcoin_kernel-->libquantumcoin_crypto;
libquantumcoin_kernel-->libquantumcoin_util;

libquantumcoin_node-->libquantumcoin_consensus;
libquantumcoin_node-->libquantumcoin_crypto;
libquantumcoin_node-->libquantumcoin_kernel;
libquantumcoin_node-->libquantumcoin_common;
libquantumcoin_node-->libquantumcoin_util;

libquantumcoinqt-->libquantumcoin_common;
libquantumcoinqt-->libquantumcoin_util;

libquantumcoin_util-->libquantumcoin_crypto;

libquantumcoin_wallet-->libquantumcoin_common;
libquantumcoin_wallet-->libquantumcoin_crypto;
libquantumcoin_wallet-->libquantumcoin_util;

libquantumcoin_wallet_tool-->libquantumcoin_wallet;
libquantumcoin_wallet_tool-->libquantumcoin_util;

classDef bold stroke-width:2px, font-weight:bold, font-size: smaller;
class quantumcoin-qt,quantumcoind,quantumcoin-cli,quantumcoin-wallet bold
```
</td></tr><tr><td>

**Dependency graph**. Arrows show linker symbol dependencies. *Crypto* lib depends on nothing. *Util* lib is depended on by everything. *Kernel* lib depends only on consensus, crypto, and util.

</td></tr></table>

- The graph shows what _linker symbols_ (functions and variables) from each library other libraries can call and reference directly, but it is not a call graph. For example, there is no arrow connecting *libquantumcoin_wallet* and *libquantumcoin_node* libraries, because these libraries are intended to be modular and not depend on each other's internal implementation details. But wallet code is still able to call node code indirectly through the `interfaces::Chain` abstract class in [`interfaces/chain.h`](../../src/interfaces/chain.h) and node code calls wallet code through the `interfaces::ChainClient` and `interfaces::Chain::Notifications` abstract classes in the same file. In general, defining abstract classes in [`src/interfaces/`](../../src/interfaces/) can be a convenient way of avoiding unwanted direct dependencies or circular dependencies between libraries.

- *libquantumcoin_crypto* should be a standalone dependency that any library can depend on, and it should not depend on any other libraries itself.

- *libquantumcoin_consensus* should only depend on *libquantumcoin_crypto*, and all other libraries besides *libquantumcoin_crypto* should be allowed to depend on it.

- *libquantumcoin_util* should be a standalone dependency that any library can depend on, and it should not depend on other libraries except *libquantumcoin_crypto*. It provides basic utilities that fill in gaps in the C++ standard library and provide lightweight abstractions over platform-specific features. Since the util library is distributed with the kernel and is usable by kernel applications, it shouldn't contain functions that external code shouldn't call, like higher level code targeted at the node or wallet. (*libquantumcoin_common* is a better place for higher level code, or code that is meant to be used by internal applications only.)

- *libquantumcoin_common* is a home for miscellaneous shared code used by different QuantumCoin Core applications. It should not depend on anything other than *libquantumcoin_util*, *libquantumcoin_consensus*, and *libquantumcoin_crypto*.

- *libquantumcoin_kernel* should only depend on *libquantumcoin_util*, *libquantumcoin_consensus*, and *libquantumcoin_crypto*.

- The only thing that should depend on *libquantumcoin_kernel* internally should be *libquantumcoin_node*. GUI and wallet libraries *libquantumcoinqt* and *libquantumcoin_wallet* in particular should not depend on *libquantumcoin_kernel* and the unneeded functionality it would pull in, like block validation. To the extent that GUI and wallet code need scripting and signing functionality, they should be able to get it from *libquantumcoin_consensus*, *libquantumcoin_common*, *libquantumcoin_crypto*, and *libquantumcoin_util*, instead of *libquantumcoin_kernel*.

- GUI, node, and wallet code internal implementations should all be independent of each other, and the *libquantumcoinqt*, *libquantumcoin_node*, *libquantumcoin_wallet* libraries should never reference each other's symbols. They should only call each other through [`src/interfaces/`](../../src/interfaces/) abstract interfaces.

## Work in progress

- Validation code is moving from *libquantumcoin_node* to *libquantumcoin_kernel* as part of [The libquantumcoinkernel Project #27587](https://github.com/quantumcoin/quantumcoin/issues/27587)
