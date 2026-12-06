#ifndef MAIN_HPP
#define MAIN_HPP

#include <vector>
#include <string>

class IExchangeRateService {
public:
    virtual ~IExchangeRateService() = default;
    virtual double GetRate(const std::string& fromCurrency, const std::string& toCurrency) = 0;
};

class PricingService {
public:
    PricingService(IExchangeRateService* exchangeRateService);

    double ConvertPrice(double amount, const std::string& fromCurrency, const std::string& toCurrency);
    
    // Implement CalculateBulkPrices to make the test pass
    std::vector<double> CalculateBulkPrices(const std::vector<double>& amounts, const std::string& fromcurrency, const std::string& toCurrency);
private:
    IExchangeRateService* exchangeRateService;
};

#endif  // MAIN_HPP