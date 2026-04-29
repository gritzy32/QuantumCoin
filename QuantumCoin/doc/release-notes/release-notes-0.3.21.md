Binaries for QuantumCoin version 0.3.21 are available at:
  https://sourceforge.net/projects/quantumcoin/files/QuantumCoin/quantumcoin-0.3.21/

Changes and new features from the 0.3.20 release include:

* Universal Plug and Play support.  Enable automatic opening of a port for incoming connections by running quantumcoin or quantumcoind with the - -upnp=1 command line switch or using the Options dialog box.

* Support for full-precision quantumcoin amounts.  You can now send, and quantumcoin will display, quantumcoin amounts smaller than 0.01.  However, sending fewer than 0.01 quantumcoins still requires a 0.01 quantumcoin fee (so you can send 1.0001 quantumcoins without a fee, but you will be asked to pay a fee if you try to send 0.0001).

* A new method of finding quantumcoin nodes to connect with, via DNS A records. Use the -dnsseed option to enable.

For developers, changes to quantumcoin's remote-procedure-call API:

* New rpc command "sendmany" to send quantumcoins to more than one address in a single transaction.

* Several bug fixes, including a serious intermittent bug that would sometimes cause quantumcoind to stop accepting rpc requests. 

* -logtimestamps option, to add a timestamp to each line in debug.log.

* Immature blocks (newly generated, under 120 confirmations) are now shown in listtransactions.
