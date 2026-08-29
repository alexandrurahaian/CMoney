# CMoney

To get started, run 'help' for a list of commands.

To configure the global.cmcfg configuration file, edit the file in a text editor such as Notepad or Notepad++ or use the built in changeXXX commands.

## Features
### Currency conversion support:
Currencies can be converted into other currencies by using the 'cnvtranam' or 'cnvacc' commands.
The conversion rates are stored in 'conversion_rates.cmcfg'. 'default_conversion_rates.cmcfg' is used as a fallback in case
the user attempts a conversion without internet access. The default file is updated automatically along with the main conversion file
every 12 hours.

### Accounts
Accounts can be created with the 'makeacc' command.
To run any account commands, you first have to load an acccount into memory using 'loadacc' (only 1 account may be loaded at a time).
Accounts store total balance, creation date, category, and default currency at the beginning of the file, in the header.
Transactions can be added using addtran, and removed using rmvtran. 
To view a list of all transactions, use ltran.

### Transactions
Transactions are added to an account using addtran.
Transactions can be of the following types:
1. income --> represents a transaction that will be added to the account balance.
2. in_transfer --> represents a transfer transaction, acts the same as an income transaction.
3. expense --> represents a transaction that will subtracted from the account balance.
4. out_transfer -->  represents a transfer transaction, acts the same as an expense transaction.

Transactions can be of any currency and the transaction amount is automatically converted to the default account currency when its added to the account balance.

### Account file obfuscation
Account files may be obfuscated using the 'obfuscate' command.
This command scrambles the contents of the account file and changes its extension to '.o_cmacc'.
Obfuscation may be reversed by the 'deobfuscate' command.
