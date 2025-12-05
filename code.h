#ifndef CODE_HPP
#define CODE_HPP

#include <string>
#include <vector>

enum class StatusCode
{
    SUCCESS,
    ACCOUNT_NOT_FOUND,
    INVALID_PASSWORD,
    INSUFFICIENT_FUNDS,
    INVALID_AMOUNT
};

class Account
{
public:
    Account(int acc_num, const std::string& acc_holder, const std::string& pass);

    StatusCode deposit(double amount, const std::string& pass);
    StatusCode withdraw(double amount, const std::string& pass);
    StatusCode printBalance(const std::string& pass);
    StatusCode printTransactionHistory(const std::string& pass);

    int getAccountNumber() const { return m_account_number; }

private:
    void updateTransactions(double amount);

private:
    int m_account_number;
    std::string m_account_holder_name;
    double m_balance;
    std::vector<double> m_transaction_history;
    std::string m_password;
};

class Bank
{
public:
    Bank();

    bool passwordStrength(const std::string& pass);

    StatusCode addAccount(const std::string& acc_holder, const std::string& pass);
    StatusCode bankDeposit(int acc_num, double amount, const std::string& pass);
    StatusCode bankWithdraw(int acc_num, double amount, const std::string& pass);
    StatusCode balanceInquiry(int acc_num, const std::string& pass);
    StatusCode transactionHistory(int acc_num, const std::string& pass);

    int getLastAccountNumber();

private:
    int m_next_account_num;
    std::vector<Account> m_accounts;
};

#endif
