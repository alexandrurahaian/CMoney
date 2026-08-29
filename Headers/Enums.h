//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_ENUMS_H
#define CMONEY_ENUMS_H
#include <string_view>
#include <array>

enum class Date : uint8_t {
    DDMMYY, // 20/02/26
    DDMMYYYY, // 20/02/2026
    YYMMDD, // 26/02/20
    YYYYMMDD, // 2026/02/20
    MMDDYY, // 02/20/26
    MMDDYYYY, // 02/20/2026
    UNKNOWN // Fallback
};

constexpr std::array<std::pair<std::string_view, Date>, 6> DateMap
{
    {{"DD-MM-YY", Date::DDMMYY},
    {"DD-MM-YYYY", Date::DDMMYYYY},
    {"YY-MM-DD", Date::YYMMDD},
    {"YYYY-MM-DD", Date::YYYYMMDD},
    {"MM-DD-YY", Date::MMDDYY},
    {"MM-DD-YYYY", Date::MMDDYYYY}}
};

enum class Currency : uint8_t {
    AED,
    AFN,
    ALL,
    AMD,
    ANG,
    AOA,
    ARS,
    AUD,
    AWG,
    AZN,
    BAM,
    BBD,
    BDT,
    BGN,
    BHD,
    BIF,
    BMD,
    BND,
    BOB,
    BRL,
    BSD,
    BTN,
    BWP,
    BYN,
    BZD,
    CAD,
    CDF,
    CHF,
    CLP,
    CNY,
    COP,
    CRC,
    CUP,
    CVE,
    CZK,
    DJF,
    DKK,
    DOP,
    DZD,
    EGP,
    ERN,
    ETB,
    EUR,
    FJD,
    FKP,
    GBP,
    GEL,
    GHS,
    GIP,
    GMD,
    GNF,
    GTQ,
    GYD,
    HKD,
    HNL,
    HTG,
    HUF,
    IDR,
    ILS,
    INR,
    IQD,
    IRR,
    ISK,
    JMD,
    JOD,
    JPY,
    KES,
    KGS,
    KHR,
    KMF,
    KPW,
    KRW,
    KWD,
    KYD,
    KZT,
    LAK,
    LBP,
    LKR,
    LRD,
    LSL,
    LYD,
    MAD,
    MDL,
    MGA,
    MKD,
    MMK,
    MNT,
    MOP,
    MRU,
    MUR,
    MVR,
    MWK,
    MXN,
    MYR,
    MZN,
    NAD,
    NGN,
    NIO,
    NOK,
    NPR,
    NZD,
    OMR,
    PAB,
    PEN,
    PGK,
    PHP,
    PKR,
    PLN,
    PYG,
    QAR,
    RON,
    RSD,
    RUB,
    RWF,
    SAR,
    SBD,
    SCR,
    SDG,
    SEK,
    SGD,
    SHP,
    SLE,
    SOS,
    SRD,
    SSP,
    STN,
    SVC,
    SYP,
    SZL,
    THB,
    TJS,
    TMT,
    TND,
    TOP,
    TRY,
    TTD,
    TWD,
    TZS,
    UAH,
    UGX,
    USD,
    UYU,
    UZS,
    VES,
    VND,
    VUV,
    WST,
    XAF,
    XCD,
    XOF,
    XPF,
    YER,
    ZAR,
    ZMW,
    ZWG,
    UNKNOWN
};

constexpr std::array<std::pair<std::string_view, Currency>, 155> CurrencyMap = {{
    {"AED", Currency::AED}, {"AFN", Currency::AFN}, {"ALL", Currency::ALL},
    {"AMD", Currency::AMD}, {"ANG", Currency::ANG}, {"AOA", Currency::AOA},
    {"ARS", Currency::ARS}, {"AUD", Currency::AUD}, {"AWG", Currency::AWG},
    {"AZN", Currency::AZN}, {"BAM", Currency::BAM}, {"BBD", Currency::BBD},
    {"BDT", Currency::BDT}, {"BGN", Currency::BGN}, {"BHD", Currency::BHD},
    {"BIF", Currency::BIF}, {"BMD", Currency::BMD}, {"BND", Currency::BND},
    {"BOB", Currency::BOB}, {"BRL", Currency::BRL}, {"BSD", Currency::BSD},
    {"BTN", Currency::BTN}, {"BWP", Currency::BWP}, {"BYN", Currency::BYN},
    {"BZD", Currency::BZD}, {"CAD", Currency::CAD}, {"CDF", Currency::CDF},
    {"CHF", Currency::CHF}, {"CLP", Currency::CLP}, {"CNY", Currency::CNY},
    {"COP", Currency::COP}, {"CRC", Currency::CRC}, {"CUP", Currency::CUP},
    {"CVE", Currency::CVE}, {"CZK", Currency::CZK}, {"DJF", Currency::DJF},
    {"DKK", Currency::DKK}, {"DOP", Currency::DOP}, {"DZD", Currency::DZD},
    {"EGP", Currency::EGP}, {"ERN", Currency::ERN}, {"ETB", Currency::ETB},
    {"EUR", Currency::EUR}, {"FJD", Currency::FJD}, {"FKP", Currency::FKP},
    {"GBP", Currency::GBP}, {"GEL", Currency::GEL}, {"GHS", Currency::GHS},
    {"GIP", Currency::GIP}, {"GMD", Currency::GMD}, {"GNF", Currency::GNF},
    {"GTQ", Currency::GTQ}, {"GYD", Currency::GYD}, {"HKD", Currency::HKD},
    {"HNL", Currency::HNL}, {"HTG", Currency::HTG}, {"HUF", Currency::HUF},
    {"IDR", Currency::IDR}, {"ILS", Currency::ILS}, {"INR", Currency::INR},
    {"IQD", Currency::IQD}, {"IRR", Currency::IRR}, {"ISK", Currency::ISK},
    {"JMD", Currency::JMD}, {"JOD", Currency::JOD}, {"JPY", Currency::JPY},
    {"KES", Currency::KES}, {"KGS", Currency::KGS}, {"KHR", Currency::KHR},
    {"KMF", Currency::KMF}, {"KPW", Currency::KPW}, {"KRW", Currency::KRW},
    {"KWD", Currency::KWD}, {"KYD", Currency::KYD}, {"KZT", Currency::KZT},
    {"LAK", Currency::LAK}, {"LBP", Currency::LBP}, {"LKR", Currency::LKR},
    {"LRD", Currency::LRD}, {"LSL", Currency::LSL}, {"LYD", Currency::LYD},
    {"MAD", Currency::MAD}, {"MDL", Currency::MDL}, {"MGA", Currency::MGA},
    {"MKD", Currency::MKD}, {"MMK", Currency::MMK}, {"MNT", Currency::MNT},
    {"MOP", Currency::MOP}, {"MRU", Currency::MRU}, {"MUR", Currency::MUR},
    {"MVR", Currency::MVR}, {"MWK", Currency::MWK}, {"MXN", Currency::MXN},
    {"MYR", Currency::MYR}, {"MZN", Currency::MZN}, {"NAD", Currency::NAD},
    {"NGN", Currency::NGN}, {"NIO", Currency::NIO}, {"NOK", Currency::NOK},
    {"NPR", Currency::NPR}, {"NZD", Currency::NZD}, {"OMR", Currency::OMR},
    {"PAB", Currency::PAB}, {"PEN", Currency::PEN}, {"PGK", Currency::PGK},
    {"PHP", Currency::PHP}, {"PKR", Currency::PKR}, {"PLN", Currency::PLN},
    {"PYG", Currency::PYG}, {"QAR", Currency::QAR}, {"RON", Currency::RON},
    {"RSD", Currency::RSD}, {"RUB", Currency::RUB}, {"RWF", Currency::RWF},
    {"SAR", Currency::SAR}, {"SBD", Currency::SBD}, {"SCR", Currency::SCR},
    {"SDG", Currency::SDG}, {"SEK", Currency::SEK}, {"SGD", Currency::SGD},
    {"SHP", Currency::SHP}, {"SLE", Currency::SLE}, {"SOS", Currency::SOS},
    {"SRD", Currency::SRD}, {"SSP", Currency::SSP}, {"STN", Currency::STN},
    {"SVC", Currency::SVC}, {"SYP", Currency::SYP}, {"SZL", Currency::SZL},
    {"THB", Currency::THB}, {"TJS", Currency::TJS}, {"TMT", Currency::TMT},
    {"TND", Currency::TND}, {"TOP", Currency::TOP}, {"TRY", Currency::TRY},
    {"TTD", Currency::TTD}, {"TWD", Currency::TWD}, {"TZS", Currency::TZS},
    {"UAH", Currency::UAH}, {"UGX", Currency::UGX}, {"USD", Currency::USD}, {"UYU", Currency::UYU},
    {"UZS", Currency::UZS}, {"VES", Currency::VES}, {"VND", Currency::VND},
    {"VUV", Currency::VUV}, {"WST", Currency::WST}, {"XAF", Currency::XAF},
    {"XCD", Currency::XCD}, {"XOF", Currency::XOF}, {"XPF", Currency::XPF},
    {"YER", Currency::YER}, {"ZAR", Currency::ZAR}, {"ZMW", Currency::ZMW},
    {"ZWG", Currency::ZWG}
}};

enum class TimeUnit : uint8_t {
    y, // year
    M, // month
    d, // day
    h, // hour
    m, // minute
    s, // second
    UNKNOWN
};

constexpr std::array<std::pair<std::string_view, TimeUnit>, 6> TimeUnitsMap
{
    {
        {"y", TimeUnit::y},
        {"M", TimeUnit::M},
        {"d", TimeUnit::d},
        {"h", TimeUnit::h},
        {"m", TimeUnit::m},
        {"s", TimeUnit::s},
    }
};

enum class TransactionType : uint8_t {
    OutTransfer,
    InTransfer,
    Income,
    Expense,
    UNKNOWN
};

enum class TransactionDeleteOption : uint8_t {
    ExactBalanceAmount,
    BelowBalanceAmount,
    AboveBalanceAmount,

    TransactionType,
    TransactionIndex,

    ExactDate,
    BeforeDate,
    AfterDate,

    TransactionName,

    UNKNOWN
};

constexpr std::array<std::pair<std::string_view, TransactionDeleteOption>, 9> TransactionDeleteOptionsMap
{
  {
      {"exact_am", TransactionDeleteOption::ExactBalanceAmount},
      {"below_am", TransactionDeleteOption::BelowBalanceAmount},
      {"above_am", TransactionDeleteOption::AboveBalanceAmount},
      {"type", TransactionDeleteOption::TransactionType},
      {"exact_date", TransactionDeleteOption::ExactDate},
      {"before_date", TransactionDeleteOption::BeforeDate},
      {"after_date", TransactionDeleteOption::AfterDate},
      {"name", TransactionDeleteOption::TransactionName},
      {"index", TransactionDeleteOption::TransactionIndex},
  }
};

constexpr std::array<std::pair<std::string_view, TransactionType>, 4> TransactionTypeMap
{
    {
        {"out_transfer", TransactionType::OutTransfer},
        {"in_transfer", TransactionType::InTransfer},
        {"income", TransactionType::Income},
        {"expense", TransactionType::Expense},
        }
};

enum class AccountType : uint8_t {
    Checking,
    Savings,
    Cash,

    CreditCard,
    Loan,

    Investment,
    Crypto,
    Asset,

    UNKNOWN
};

enum class AccountGroup : uint8_t {
    Assets,
    Liabilities,
    UNKNOWN
};

constexpr std::array<std::pair<std::string_view, AccountType>, 8> AccountTypeMap
{
    {
        {"checking", AccountType::Checking},
        {"savings", AccountType::Savings},
        {"cash", AccountType::Cash},
        {"creditcard", AccountType::CreditCard},
        {"loan", AccountType::Loan},
        {"investment", AccountType::Investment},
        {"crypto", AccountType::Crypto},
        {"asset", AccountType::Asset}
    }
};

enum class AccountMergeType : uint8_t {
    AssetsOnly,
    LiabilitiesOnly,
    Full
};

#endif //CMONEY_ENUMS_H
