#include "main.hpp"
#include <stdexcept>
#include <vector>

PricingService::PricingService(IExchangeRateService* exchangeRateService)
    : exchangeRateService(exchangeRateService) {}

double PricingService::ConvertPrice(double amount, const std::string& fromCurrency, const std::string& toCurrency) {
    if (amount < 0) {
        throw std::invalid_argument("Amount cannot be negative");
    }
    
    if (fromCurrency == toCurrency) {
        return amount;
    }
    
    double rate = exchangeRateService->GetRate(fromCurrency, toCurrency);
    return amount * rate;
}

std::vector<double> PricingService::CalculateBulkPrices(const std::vector<double>& amounts, const std::string& fromcurrency, const std::string& toCurrency)
{
    auto rate = exchangeRateService -> GetRate(fromcurrency , toCurrency);
    
    std::vector<double>results;
    for(auto amount : amounts)
    {
        results.push_back(amount * rate);
    }
    
    return results;
}

// Implement CalculateBulkPrices to make the test pass