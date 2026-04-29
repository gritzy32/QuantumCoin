// Copyright (c) 2011-present The QuantumCoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef QUANTUMCOIN_QT_BITCOINADDRESSVALIDATOR_H
#define QUANTUMCOIN_QT_BITCOINADDRESSVALIDATOR_H

#include <QValidator>

/** Base58 entry widget validator, checks for valid characters and
 * removes some whitespace.
 */
class QuantumCoinAddressEntryValidator : public QValidator
{
    Q_OBJECT

public:
    explicit QuantumCoinAddressEntryValidator(QObject *parent);

    State validate(QString &input, int &pos) const override;
};

/** QuantumCoin address widget validator, checks for a valid quantumcoin address.
 */
class QuantumCoinAddressCheckValidator : public QValidator
{
    Q_OBJECT

public:
    explicit QuantumCoinAddressCheckValidator(QObject *parent);

    State validate(QString &input, int &pos) const override;
};

#endif // QUANTUMCOIN_QT_BITCOINADDRESSVALIDATOR_H
