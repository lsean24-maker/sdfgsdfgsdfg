#include <iostream>
#include <cctype>

#if __has_include("code.hpp")
    #include "code.hpp"
#elif __has_include("../code.hpp")
    #include "../code.hpp"
#else
    #error "code.hpp not found"
#endif

// ===================== Account class =====================

// Constructor
Account::Account(int acc_num, const std::string& acc_holder, const std::string& pass)
    : m_account_number{ acc_num },
      m_account_holder_name{ acc_holder },
      m_balance{ 0.0 },
      m_transaction_history{},
      m_password{ pass }
{
}

// Push amount into history AND update balance
void Account::updateTransactions(double amount)
{
    m_balance += amount;
    m_transaction_history.push_back(amount);
}

// Deposit
StatusCode Account::deposit(double amount, const std::string& pass)
{
    // 1. Check password
    if (pass != m_password)
    {
        return StatusCode::INVALID_PASSWORD;
    }

    // 2. Check amount value
    if (amount <= 0.0)
    {
        return StatusCode::INVALID_AMOUNT;
    }

    // 3. Deposit amount
    // 4. Update transaction history (+x)
    updateTransactions(amount);

    return StatusCode::SUCCESS;
}

// Withdraw
StatusCode Account::withdraw(double amount, const std::string& pass)
{
    // 1. Check password
    if (pass != m_password)
    {
        return StatusCode::INVALID_PASSWORD;
    }

    // 2. Check amount value
    if (amount <= 0.0)
    {
        return StatusCode::INVALID_AMOUNT;
    }

    // 3. Check sufficient balance
    if (amount > m_balance)
    {
        return StatusCode::INSUFFICIENT_BALANCE;
    }

    // 4. Withdraw (negative amount) and update history
    updateTransactions(-amount);

    return StatusCode::SUCCESS;
}

// Print balance
StatusCode Account::printBalance(const std::string& pass)
{
    if (pass != m_password)
    {
        return StatusCode::INVALID_PASSWORD;
    }

    std::cout << "Balance for Account Number " << m_account_number
              << ": $" << m_balance << std::endl;

    return StatusCode::SUCCESS;
}

// Print transaction history (latest to oldest)
StatusCode Account::printTransactionHistory(const std::string& pass)
{
    if (pass != m_password)
    {
        return StatusCode::INVALID_PASSWORD;
    }

    std::cout << "Transaction History for Account Number "
              << m_account_number << ":" << std::endl;

    // Print from latest to oldest, separated by tabs, ends with newline
    for (int i = static_cast<int>(m_transaction_history.size()) - 1; i >= 0; --i)
    {
        std::cout << m_transaction_history[i];
        if (i > 0)
        {
            std::cout << '\t';
        }
    }
    std::cout << std::endl;

    return StatusCode::SUCCESS;
}

// ===================== Bank class =====================

// Helper: check password strength
bool Bank::passwordStrength(const std::string& pass)
{
    // At least 7 characters, at least one uppercase, at least one digit,
    // and at least one of '@', '#', '$', '%'
    if (pass.length() < 7)
        return false;

    bool hasUpper = false;
    bool hasDigit = false;
    bool hasSpecial = false;

    for (char ch : pass)
    {
        if (std::isupper(static_cast<unsigned char>(ch)))
            hasUpper = true;
        if (std::isdigit(static_cast<unsigned char>(ch)))
            hasDigit = true;
        if (ch == '@' || ch == '#' || ch == '$' || ch == '%')
            hasSpecial = true;
    }

    return hasUpper && hasDigit && hasSpecial;
}

// Return the latest account number created
int Bank::getLastAccountNumber()
{
    // m_next_account_num always stores the next number to be assigned,
    // so the last created account has number (m_next_account_num - 1).
    return m_next_account_num - 1;
}

// Add a new account
StatusCode Bank::addAccount(const std::string& acc_holder, const std::string& pass)
{
    // Check password strength first
    if (!passwordStrength(pass))
    {
        return StatusCode::WEAK_PASSWORD;
    }

    // Create account with current m_next_account_num
    Account newAcc(m_next_account_num, acc_holder, pass);
    m_accounts.push_back(newAcc);

    // Increment for the next account to be created
    ++m_next_account_num;

    return StatusCode::SUCCESS;
}

// Bank deposit wrapper
StatusCode Bank::bankDeposit(int acc_num, double amount, const std::string& pass)
{
    // 1. Verify account exists
    for (auto& acc : m_accounts)
    {
        if (acc.m_account_number == acc_num)
        {
            // 2. Use Account::deposit to handle amount/password checks
            return acc.deposit(amount, pass);
        }
    }

    return StatusCode::INVALID_ACCOUNT;
}

// Bank withdraw wrapper
StatusCode Bank::bankWithdraw(int acc_num, double amount, const std::string& pass)
{
    // 1. Verify account exists
    for (auto& acc : m_accounts)
    {
        if (acc.m_account_number == acc_num)
        {
            // 2. Use Account::withdraw to handle all other logic
            return acc.withdraw(amount, pass);
        }
    }

    return StatusCode::INVALID_ACCOUNT;
}

// Balance inquiry
StatusCode Bank::balanceInquiry(int acc_num, const std::string& pass)
{
    // 1. Verify account exists
    for (auto& acc : m_accounts)
    {
        if (acc.m_account_number == acc_num)
        {
            // 2. Print balance via Account
            return acc.printBalance(pass);
        }
    }

    return StatusCode::INVALID_ACCOUNT;
}

// Transaction history inquiry
StatusCode Bank::transactionHistory(int acc_num, const std::string& pass)
{
    // 1. Verify account exists
    for (auto& acc : m_accounts)
    {
        if (acc.m_account_number == acc_num)
        {
            // 2. Print transaction history via Account
            return acc.printTransactionHistory(pass);
        }
    }

    return StatusCode::INVALID_ACCOUNT;
}

