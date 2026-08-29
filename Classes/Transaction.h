//
// Created by alexa on 21/08/2026.
//

#ifndef CMONEY_TRANSACTION_H
#define CMONEY_TRANSACTION_H
#include "../Headers/Enums.h"
#include <string>
#include "DateObject.h"

struct TransactionOptions {
    TransactionType _type = TransactionType::UNKNOWN;
    DateObject _date = DateObject::GetCurrentDate();
    double _amount = 0;
    std::string _title;
    std::string _category = "Uncategorised";
    std::string _comment = "<no comment>";
    Currency currency = Currency::UNKNOWN;
};
class Transaction {
private:
    TransactionType transactionType;
    Money transactionAmount = {"0"};
    std::string transactionTitle;
    std::string transactionComment;
    std::string transactionCategory;
    DateObject transactionDate;
    Currency transactionCurrency;
public:
    Transaction(const TransactionOptions& options) {
        transactionType = options._type;
        if (transactionType == TransactionType::UNKNOWN) return;
        transactionAmount = {std::to_string(options._amount)};
        transactionTitle = options._title;
        transactionCategory = options._category;
        transactionDate = options._date;
        transactionComment = options._comment;
        transactionCurrency = (options.currency == Currency::UNKNOWN ? globalConfig::default_currency : options.currency);
    }

    double getTransactionAmount() const {return transactionAmount.toDouble();}
    void changeBalance(const double& newBalance) {transactionAmount = Money(std::to_string(newBalance));};
    void setDateFormat(const Date& newDateFormat) {transactionDate.setDateFormat(newDateFormat);};
    void changeTransactionAmount(const double& newAm, const Currency& newCurrency) {
        transactionAmount = Money(std::to_string(newAm));
        transactionCurrency = newCurrency;
    }
    DateObject getTransactionDate() const {return transactionDate;}
    TransactionType getTransactionType() const {return transactionType;}
    Currency getTransactionCurrency() const {return transactionCurrency;}
    std::string getTransactionTitle() const {return transactionTitle;}
    std::string getTransactionCategory() const {return transactionCategory;}
    std::string getTransactionComment() const {return transactionComment;}
    std::string string(const Date& dateFormat = globalConfig::date_format) const {
        std::string_view currencyStr = GetStringFromCurrency(transactionCurrency);

        std::string_view dir;
        switch (transactionType) {
            case TransactionType::OutTransfer: dir = "<<<-->> "; break;
            case TransactionType::Income:      dir = "-->> ";    break;
            case TransactionType::InTransfer:  dir = "<<-->>> "; break;
            case TransactionType::Expense:     dir = "<<-- ";    break;
            default:                           dir = "";        break;
        }

        // Clean amount formatting (2 decimal places)
        std::string amountStr = std::format("{:.2f}", getTransactionAmount());

        std::string transAmStr = (globalConfig::currency_position == 0)
            ? std::format("{} {}", currencyStr, amountStr)
            : std::format("{} {}", amountStr, currencyStr);

        return std::format("[{}] [ TRANSACTION ] {}{} | {}, {} ||| {}",
            transactionDate.AsString(true, dateFormat),
            dir,
            transAmStr,
            transactionTitle,
            transactionComment,
            transactionCategory
        );
    }
};


#endif //CMONEY_TRANSACTION_H