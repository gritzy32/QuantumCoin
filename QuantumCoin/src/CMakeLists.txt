# Copyright (c) 2023-present The QuantumCoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or https://opensource.org/license/mit/.

include(AddWindowsResources)

configure_file(${PROJECT_SOURCE_DIR}/cmake/quantumcoin-build-config.h.in quantumcoin-build-config.h USE_SOURCE_PERMISSIONS @ONLY)
include_directories(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

#=============================
# Subprojects
#=============================
# Subprojects include subdirectories that do or could have tests
# and/or benchmark binaries, such as all subtrees and univalue.
# These need to be included before CMAKE_*_OUTPUT_DIRECTORY variables
# are set, so output locations of subproject tests and libraries are
# not overridden.
include(../cmake/crc32c.cmake)
include(../cmake/leveldb.cmake)
include(../cmake/minisketch.cmake)
add_subdirectory(univalue)
if (ENABLE_IPC AND NOT WITH_EXTERNAL_LIBMULTIPROCESS)
  include(../cmake/libmultiprocess.cmake)
  add_libmultiprocess(ipc/libmultiprocess)
endif()
include(../cmake/secp256k1.cmake)
add_secp256k1(secp256k1)

# Set top-level target output locations.
if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
endif()
if(NOT CMAKE_LIBRARY_OUTPUT_DIRECTORY)
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
endif()
if(NOT CMAKE_ARCHIVE_OUTPUT_DIRECTORY)
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
endif()

add_custom_target(generate_build_info
  BYPRODUCTS ${PROJECT_BINARY_DIR}/src/quantumcoin-build-info.h
  COMMAND ${CMAKE_COMMAND} -DBUILD_INFO_HEADER_PATH=${PROJECT_BINARY_DIR}/src/quantumcoin-build-info.h -DSOURCE_DIR=${PROJECT_SOURCE_DIR} -P ${PROJECT_SOURCE_DIR}/cmake/script/GenerateBuildInfo.cmake
  COMMENT "Generating quantumcoin-build-info.h"
  VERBATIM
)
add_library(quantumcoin_clientversion STATIC
  clientversion.cpp
)
target_link_libraries(quantumcoin_clientversion
  PRIVATE
    core_interface
)
add_dependencies(quantumcoin_clientversion generate_build_info)

add_subdirectory(crypto)
add_subdirectory(util)
if(ENABLE_IPC)
  add_subdirectory(ipc)
else()
  add_library(quantumcoin_ipc STATIC EXCLUDE_FROM_ALL ipc/stub.cpp)
endif()

add_library(quantumcoin_consensus STATIC EXCLUDE_FROM_ALL
  arith_uint256.cpp
  consensus/merkle.cpp
  consensus/tx_check.cpp
  hash.cpp
  primitives/block.cpp
  primitives/transaction.cpp
  pubkey.cpp
  script/interpreter.cpp
  script/script.cpp
  script/script_error.cpp
  uint256.cpp
)
target_link_libraries(quantumcoin_consensus
  PRIVATE
    core_interface
    quantumcoin_crypto
    secp256k1
)

if(WITH_ZMQ)
  add_subdirectory(zmq)
endif()

# Home for common functionality shared by different executables and libraries.
# Similar to `quantumcoin_util` library, but higher-level.
add_library(quantumcoin_common STATIC EXCLUDE_FROM_ALL
  addresstype.cpp
  base58.cpp
  bech32.cpp
  chain.cpp
  chainparams.cpp
  chainparamsbase.cpp
  coins.cpp
  common/args.cpp
  common/bloom.cpp
  common/config.cpp
  common/init.cpp
  common/interfaces.cpp
  common/license_info.cpp
  common/messages.cpp
  common/netif.cpp
  common/pcp.cpp
  common/run_command.cpp
  common/settings.cpp
  common/signmessage.cpp
  common/system.cpp
  common/url.cpp
  compressor.cpp
  core_io.cpp
  deploymentinfo.cpp
  external_signer.cpp
  init/common.cpp
  kernel/chainparams.cpp
  key.cpp
  key_io.cpp
  merkleblock.cpp
  musig.cpp
  net_permissions.cpp
  net_types.cpp
  netaddress.cpp
  netbase.cpp
  outputtype.cpp
  policy/feerate.cpp
  policy/policy.cpp
  pow.cpp
  protocol.cpp
  psbt.cpp
  rpc/rawtransaction_util.cpp
  rpc/request.cpp
  rpc/util.cpp
  scheduler.cpp
  script/descriptor.cpp
  script/miniscript.cpp
  script/parsing.cpp
  script/sign.cpp
  script/signingprovider.cpp
  script/solver.cpp
)
target_link_libraries(quantumcoin_common
  PRIVATE
    core_interface
    quantumcoin_consensus
    quantumcoin_util
    univalue
    secp256k1
    $<TARGET_NAME_IF_EXISTS:USDT::headers>
    $<$<PLATFORM_ID:Windows>:ws2_32>
)

include(InstallBinaryComponent)

if(ENABLE_WALLET)
  add_subdirectory(wallet)

  if(BUILD_WALLET_TOOL)
    add_executable(quantumcoin-wallet
      quantumcoin-wallet.cpp
      init/quantumcoin-wallet.cpp
      wallet/wallettool.cpp
    )
    add_windows_resources(quantumcoin-wallet quantumcoin-wallet-res.rc)
    add_windows_application_manifest(quantumcoin-wallet)
    target_link_libraries(quantumcoin-wallet
      core_interface
      quantumcoin_wallet
      quantumcoin_common
      quantumcoin_util
    )
    install_binary_component(quantumcoin-wallet HAS_MANPAGE)
  endif()
endif()


# P2P and RPC server functionality used by `quantumcoind` and `quantumcoin-qt` executables.
add_library(quantumcoin_node STATIC EXCLUDE_FROM_ALL
  addrdb.cpp
  addrman.cpp
  banman.cpp
  bip324.cpp
  blockencodings.cpp
  blockfilter.cpp
  consensus/tx_verify.cpp
  dbwrapper.cpp
  deploymentstatus.cpp
  flatfile.cpp
  headerssync.cpp
  httprpc.cpp
  httpserver.cpp
  i2p.cpp
  index/base.cpp
  index/blockfilterindex.cpp
  index/coinstatsindex.cpp
  index/txindex.cpp
  index/txospenderindex.cpp
  init.cpp
  kernel/chain.cpp
  kernel/checks.cpp
  kernel/coinstats.cpp
  kernel/context.cpp
  kernel/cs_main.cpp
  kernel/disconnected_transactions.cpp
  kernel/mempool_removal_reason.cpp
  mapport.cpp
  net.cpp
  net_processing.cpp
  netgroup.cpp
  node/abort.cpp
  node/blockmanager_args.cpp
  node/blockstorage.cpp
  node/caches.cpp
  node/chainstate.cpp
  node/chainstatemanager_args.cpp
  node/coin.cpp
  node/coins_view_args.cpp
  node/connection_types.cpp
  node/context.cpp
  node/database_args.cpp
  node/eviction.cpp
  node/interface_ui.cpp
  node/interfaces.cpp
  node/kernel_notifications.cpp
  node/mempool_args.cpp
  node/mempool_persist.cpp
  node/mempool_persist_args.cpp
  node/miner.cpp
  node/mini_miner.cpp
  node/minisketchwrapper.cpp
  node/peerman_args.cpp
  node/psbt.cpp
  node/timeoffsets.cpp
  node/transaction.cpp
  node/txdownloadman_impl.cpp
  node/txorphanage.cpp
  node/txreconciliation.cpp
  node/utxo_snapshot.cpp
  node/warnings.cpp
  noui.cpp
  policy/ephemeral_policy.cpp
  policy/fees/block_policy_estimator.cpp
  policy/fees/block_policy_estimator_args.cpp
  policy/packages.cpp
  policy/rbf.cpp
  policy/settings.cpp
  policy/truc_policy.cpp
  private_broadcast.cpp
  rest.cpp
  rpc/blockchain.cpp
  rpc/external_signer.cpp
  rpc/fees.cpp
  rpc/mempool.cpp
  rpc/mining.cpp
  rpc/net.cpp
  rpc/node.cpp
  rpc/output_script.cpp
  rpc/rawtransaction.cpp
  rpc/server.cpp
  rpc/server_util.cpp
  rpc/signmessage.cpp
  rpc/txoutproof.cpp
  script/sigcache.cpp
  signet.cpp
  torcontrol.cpp
  txdb.cpp
  txgraph.cpp
  txmempool.cpp
  txrequest.cpp
  validation.cpp
  validationinterface.cpp
  versionbits.cpp
  $<$<TARGET_EXISTS:quantumcoin_wallet>:wallet/init.cpp>
  $<$<NOT:$<TARGET_EXISTS:quantumcoin_wallet>>:dummywallet.cpp>
)
target_link_libraries(quantumcoin_node
  PRIVATE
    core_interface
    quantumcoin_common
    quantumcoin_util
    $<TARGET_NAME_IF_EXISTS:quantumcoin_zmq>
    leveldb
    minisketch
    univalue
    Boost::headers
    $<TARGET_NAME_IF_EXISTS:libevent::core>
    $<TARGET_NAME_IF_EXISTS:libevent::extra>
    $<TARGET_NAME_IF_EXISTS:libevent::pthreads>
    $<TARGET_NAME_IF_EXISTS:USDT::headers>
)
if(WITH_EMBEDDED_ASMAP)
  target_compile_definitions(quantumcoin_node PRIVATE ENABLE_EMBEDDED_ASMAP=1)
  include(TargetDataSources)
  target_raw_data_sources(quantumcoin_node NAMESPACE node::data
    node/data/ip_asn.dat
  )
endif()

# QuantumCoin wrapper executable that can call other executables.
if(BUILD_BITCOIN_BIN)
  add_executable(quantumcoin quantumcoin.cpp)
  add_windows_resources(quantumcoin quantumcoin-res.rc)
  add_windows_application_manifest(quantumcoin)
  target_link_libraries(quantumcoin core_interface quantumcoin_common quantumcoin_util)
  install_binary_component(quantumcoin HAS_MANPAGE)
endif()

# QuantumCoin Core quantumcoind.
if(BUILD_DAEMON)
  add_executable(quantumcoind
    quantumcoind.cpp
    init/quantumcoind-init.cpp
  )
  add_windows_resources(quantumcoind quantumcoind-res.rc)
  add_windows_application_manifest(quantumcoind)
  target_link_libraries(quantumcoind
    core_interface
    quantumcoin_node
    $<TARGET_NAME_IF_EXISTS:quantumcoin_wallet>
  )
  install_binary_component(quantumcoind HAS_MANPAGE)
endif()
if(ENABLE_IPC AND BUILD_DAEMON)
  add_executable(quantumcoin-node
    quantumcoind.cpp
    init/quantumcoin-node.cpp
  )
  target_link_libraries(quantumcoin-node
    core_interface
    quantumcoin_node
    quantumcoin_ipc
    $<TARGET_NAME_IF_EXISTS:quantumcoin_wallet>
  )
  install_binary_component(quantumcoin-node INTERNAL)
endif()


add_library(quantumcoin_cli STATIC EXCLUDE_FROM_ALL
  compat/stdin.cpp
  rpc/client.cpp
)
target_link_libraries(quantumcoin_cli
  PUBLIC
    core_interface
    univalue
)


# QuantumCoin Core RPC client
if(BUILD_CLI)
  add_executable(quantumcoin-cli quantumcoin-cli.cpp init/basic.cpp)
  add_windows_resources(quantumcoin-cli quantumcoin-cli-res.rc)
  add_windows_application_manifest(quantumcoin-cli)
  target_link_libraries(quantumcoin-cli
    core_interface
    quantumcoin_cli
    quantumcoin_common
    quantumcoin_ipc
    quantumcoin_util
    libevent::core
    libevent::extra
  )
  install_binary_component(quantumcoin-cli HAS_MANPAGE)
endif()


if(BUILD_TX)
  add_executable(quantumcoin-tx quantumcoin-tx.cpp)
  add_windows_resources(quantumcoin-tx quantumcoin-tx-res.rc)
  add_windows_application_manifest(quantumcoin-tx)
  target_link_libraries(quantumcoin-tx
    core_interface
    quantumcoin_common
    quantumcoin_util
    univalue
  )
  install_binary_component(quantumcoin-tx HAS_MANPAGE)
endif()


if(BUILD_UTIL)
  add_executable(quantumcoin-util quantumcoin-util.cpp)
  add_windows_resources(quantumcoin-util quantumcoin-util-res.rc)
  add_windows_application_manifest(quantumcoin-util)
  target_link_libraries(quantumcoin-util
    core_interface
    quantumcoin_common
    quantumcoin_util
  )
  install_binary_component(quantumcoin-util HAS_MANPAGE)
endif()


if(BUILD_GUI)
  add_subdirectory(qt)
endif()


if(BUILD_KERNEL_LIB)
  add_subdirectory(kernel)
  if (BUILD_KERNEL_TEST)
    add_subdirectory(test/kernel)
  endif()
  if(BUILD_UTIL_CHAINSTATE)
    add_executable(quantumcoin-chainstate
      quantumcoin-chainstate.cpp
    )
    add_windows_application_manifest(quantumcoin-chainstate)
    target_link_libraries(quantumcoin-chainstate
      PRIVATE
        core_interface
        quantumcoinkernel
    )
    install_binary_component(quantumcoin-chainstate INTERNAL)
  endif()
endif()


add_subdirectory(test/util)
if(BUILD_BENCH)
  add_subdirectory(bench)
endif()

if(BUILD_TESTS)
  add_subdirectory(test)
endif()

if(BUILD_FUZZ_BINARY)
  add_subdirectory(test/fuzz)
endif()
