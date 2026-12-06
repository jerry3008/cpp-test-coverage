#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "../src/main.hpp"

class MockExchangeRateService : public IExchangeRateService {
public:
    MOCK_METHOD(double, GetRate, (const std::string& fromCurrency, const std::string& toCurrency), (override));
};

class PricingServiceTests : public ::testing::Test {
protected:
    MockExchangeRateService mockExchangeRateService;
    PricingService pricingService{&mockExchangeRateService};
};

TEST_F(PricingServiceTests, ConvertPrice_ShouldConvertPricesUsingExchangeRate) {
    EXPECT_CALL(mockExchangeRateService, GetRate("USD", "EUR"))
        .WillOnce(testing::Return(1.5));

    double result = pricingService.ConvertPrice(100, "USD", "EUR");

    EXPECT_EQ(150.0, result);
}

TEST_F(PricingServiceTests, ConvertPrice_ReturnsSameAmountWhenCurrenciesAreIdentical) {
    double result = pricingService.ConvertPrice(100, "USD", "USD");

    EXPECT_EQ(100.0, result);
}

TEST_F(PricingServiceTests, ConvertPrice_ThrowsErrorForNegativeAmounts) {
    EXPECT_THROW(pricingService.ConvertPrice(-100, "USD", "EUR"), std::invalid_argument);
}

TEST_F(PricingServiceTests, CalculateBulkPrices_ShouldConvertPricesUsingExchangeRate) {
    // Arrange
    // TODO: mock the rate to be 1.5
    EXPECT_CALL(mockExchangeRateService, GetRate("USD", "EUR"))
    .WillOnce(testing::Return(1.5));
    // Act
    // TODO: call CalculateBulkPrices with: [100, 200, 300], 'USD', 'EUR'
    std::vector<double> amounts = {100, 200, 300};
    std::vector<double> results = pricingService.CalculateBulkPrices(amounts, "USD", "EUR");

    // Assert
    // TODO: verify the method GetRate is called once and with correct parameters
    // TODO: verify results are as expected
    ASSERT_EQ(std::vector<double>({150, 300, 450}), results);
}