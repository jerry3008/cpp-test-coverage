#include "../src/main.hpp"
#include <gtest/gtest.h>

class ShoppingCartTest : public ::testing::Test {
protected:
    Customer regularCustomer{"1", "John Doe", "john@example.com", "123 Main St", 100, PriceLevel::Regular};
    Customer premiumCustomer{"2", "Jane Doe", "jane@example.com", "456 Elm St", 200, PriceLevel::Premium};
    Customer vipCustomer{"3", "Jim Doe", "jim@example.com", "789 Oak St", 300, PriceLevel::VIP};

    std::vector<Product> products{
        {"p1", "Laptop", 1000, 2.5, "electronics", true},
        {"p2", "Book", 20, 0.5, "books", true},
        {"p3", "Smartphone", 800, 0.3, "electronics", true}
    };

    void SetUp() override {
        // No shared cart instance - create fresh instances in each test
    }
};

TEST_F(ShoppingCartTest, ShouldInitializeWithEmptyCart) {
    ShoppingCart cart{regularCustomer};
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(0, summary.Subtotal);
}

TEST_F(ShoppingCartTest, ShouldAddItemsToCart) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.AddItem(products[1], 2);
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(1040, summary.Subtotal); // 1000 + (2 * 20)
}

TEST_F(ShoppingCartTest, ShouldAddMultipleQuantitiesOfSameItem) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.AddItem(products[0], 2);
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(3000, summary.Subtotal); // 3 * 1000
}

TEST_F(ShoppingCartTest, ShouldUpdateQuantity) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.UpdateQuantity(products[0].Id, 2);
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(2000, summary.Subtotal);
}

TEST_F(ShoppingCartTest, ShouldRemoveItemsWhenQuantitySetToZero) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.UpdateQuantity(products[0].Id, 0);
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(0, summary.Subtotal);
}

TEST_F(ShoppingCartTest, ShouldThrowErrorForOutOfStockItems) {
    ShoppingCart cart{regularCustomer};
    Product outOfStockProduct = products[0];
    outOfStockProduct.InStock = false;
    ASSERT_THROW(cart.AddItem(outOfStockProduct, 1), std::invalid_argument);
}

TEST_F(ShoppingCartTest, ShouldApplyPremiumCustomerDiscount) {
    ShoppingCart premiumCart{premiumCustomer};
    premiumCart.AddItem(products[0], 1);
    auto summary = premiumCart.GetOrderSummary(products);
    ASSERT_EQ(900, summary.Subtotal); // 10% off 1000
}

TEST_F(ShoppingCartTest, ShouldApplyVipDiscount) {
    ShoppingCart vipCart{vipCustomer};
    vipCart.AddItem(products[0], 1);
    auto summary = vipCart.GetOrderSummary(products);
    ASSERT_EQ(850, summary.Subtotal); // 15% off 1000
}

TEST_F(ShoppingCartTest, ShouldCalculateTaxCorrectly) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(100, summary.Tax); // 10% of 1000
}

TEST_F(ShoppingCartTest, ShouldApplySummer20DiscountCode) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.ApplyDiscountCode("SUMMER20");
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(200, summary.Discount); // 20% of 1000
}

TEST_F(ShoppingCartTest, ShouldAllowUpdatingDiscountCode) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.ApplyDiscountCode("SAVE10");
    cart.ApplyDiscountCode("SUMMER20");
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(200, summary.Discount); // Should use latest discount
}

TEST_F(ShoppingCartTest, ShouldCalculateBaseShippingCost) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[1], 1);
    auto shipping = cart.CalculateShippingCost(products);
    ASSERT_EQ(5.05, shipping); // Base $5 + (0.5kg * $0.1)
}

TEST_F(ShoppingCartTest, ShouldProvideShippingOver100) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    auto shipping = cart.CalculateShippingCost(products);
    ASSERT_EQ(0, shipping);
}

TEST_F(ShoppingCartTest, ShouldProvideShippingForVipCustomers) {
    ShoppingCart vipCart{vipCustomer};
    vipCart.AddItem(products[1], 1);
    auto shipping = vipCart.CalculateShippingCost(products);
    ASSERT_EQ(0, shipping);
}

TEST_F(ShoppingCartTest, ShouldCalculatePointsForMultipleItems) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[1], 5); // $100 worth of books
    auto points = cart.CalculateLoyaltyPoints(products);
    ASSERT_EQ(10, points); // 10 points for $100
}

TEST_F(ShoppingCartTest, ShouldAddBonusPointsForElectronics) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.AddItem(products[2], 1);
    auto points = cart.CalculateLoyaltyPoints(products);
    ASSERT_EQ(190, points); // 180 base points + (2 * 5) electronics bonus
}

TEST_F(ShoppingCartTest, ShouldDoublePointsForVipCustomers) {
    ShoppingCart vipCart{vipCustomer};
    vipCart.AddItem(products[0], 1);
    auto points = vipCart.CalculateLoyaltyPoints(products);
    ASSERT_EQ(180, points); // (85 points + 5 bonus) * 2 for VIP
}

TEST_F(ShoppingCartTest, ShouldGenerateCompleteOrderSummary) {
    ShoppingCart cart{regularCustomer};
    cart.AddItem(products[0], 1);
    cart.ApplyDiscountCode("SAVE10");
    auto summary = cart.GetOrderSummary(products);
    ASSERT_EQ(1000, summary.Subtotal);
    ASSERT_EQ(100, summary.Tax);
    ASSERT_EQ(100, summary.Discount);
    ASSERT_EQ(0, summary.ShippingCost);
    ASSERT_EQ(1000, summary.Total);
    ASSERT_EQ(105, summary.LoyaltyPoints);
}

TEST_F(ShoppingCartTest, ShouldCalculateComplexOrderCorrectly) {
    ShoppingCart premiumCart{premiumCustomer};
    premiumCart.AddItem(products[0], 2); // 2 laptops
    premiumCart.AddItem(products[1], 3); // 3 books
    premiumCart.ApplyDiscountCode("SUMMER20");

    auto summary = premiumCart.GetOrderSummary(products);

    double expectedSubtotal = (2 * 1000 * 0.9) + (3 * 20 * 0.9); // Premium gets 10% off

    ASSERT_EQ(expectedSubtotal, summary.Subtotal);
    ASSERT_EQ(expectedSubtotal * 0.1, summary.Tax);
    ASSERT_EQ(expectedSubtotal * 0.2, summary.Discount); // SUMMER20 gives 20% off
    ASSERT_EQ(0, summary.ShippingCost); // Free shipping over $100
    ASSERT_EQ(expectedSubtotal + (expectedSubtotal * 0.1) - (expectedSubtotal * 0.2), summary.Total);
    ASSERT_EQ(static_cast<int>(expectedSubtotal / 10) + (2 * 5), summary.LoyaltyPoints); // Base points + electronics bonus
}

// LoyaltyPointsCalculator Tests
class LoyaltyPointsCalculatorTest : public ::testing::Test {
protected:
    Customer regularCustomer{"1", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::Regular};
    Customer vipCustomer{"2", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::VIP};
    
    std::vector<Product> products{
        {"1", "Regular Product", 100, 1.0, "general", true},
        {"2", "Electronics", 200, 2.0, "electronics", true}
    };
    
    CartItemCollection cartItems;

    void SetUp() override {
        cartItems.Clear();
    }
};

TEST_F(LoyaltyPointsCalculatorTest, Calculate_WithRegularCustomer_ReturnsBasePoints) {
    cartItems.Add("1", 1);
    LoyaltyPointsCalculator calculator(regularCustomer, cartItems);
    
    int result = calculator.Calculate(products, 100);
    
    ASSERT_EQ(10, result); // 100 / 10 = 10 points
}

TEST_F(LoyaltyPointsCalculatorTest, Calculate_WithElectronicsItem_AddsBonusPoints) {
    cartItems.Add("2", 1);
    LoyaltyPointsCalculator calculator(regularCustomer, cartItems);
    
    int result = calculator.Calculate(products, 200);
    
    ASSERT_EQ(25, result); // (200 / 10) + (1 * 5) = 20 + 5 = 25 points
}

TEST_F(LoyaltyPointsCalculatorTest, Calculate_WithVipCustomer_DoublesPoints) {
    cartItems.Add("1", 1);
    LoyaltyPointsCalculator calculator(vipCustomer, cartItems);
    
    int result = calculator.Calculate(products, 100);
    
    ASSERT_EQ(20, result); // (100 / 10) * 2 = 20 points
}

TEST_F(LoyaltyPointsCalculatorTest, Calculate_WithVipAndElectronics_DoublesAllPoints) {
    cartItems.Add("2", 1);
    LoyaltyPointsCalculator calculator(vipCustomer, cartItems);
    
    int result = calculator.Calculate(products, 200);
    
    ASSERT_EQ(50, result); // ((200 / 10) + (1 * 5)) * 2 = 50 points
}

// ShippingCalculator Tests
class ShippingCalculatorTest : public ::testing::Test {
protected:
    Customer regularCustomer{"1", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::Regular};
    Customer vipCustomer{"2", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::VIP};
    
    std::vector<Product> products{
        {"1", "Light Product", 50, 0.5, "general", true},
        {"2", "Heavy Product", 150, 3.0, "general", true}
    };
    
    CartItemCollection cartItems;

    void SetUp() override {
        cartItems.Clear();
    }
};

TEST_F(ShippingCalculatorTest, Calculate_WithLowSubtotal_ReturnsShippingCost) {
    cartItems.Add("1", 1);
    ShippingCalculator calculator(regularCustomer, cartItems);
    
    double result = calculator.Calculate(products, 50);
    
    ASSERT_EQ(5.05, result); // Base 5.0 + (0.5 * 0.1) = 5.05
}

TEST_F(ShippingCalculatorTest, Calculate_WithHighSubtotal_ReturnsFreeShipping) {
    cartItems.Add("2", 1);
    ShippingCalculator calculator(regularCustomer, cartItems);
    
    double result = calculator.Calculate(products, 150);
    
    ASSERT_EQ(0, result); // Free shipping for orders > 100
}

TEST_F(ShippingCalculatorTest, Calculate_WithVipCustomer_ReturnsFreeShipping) {
    cartItems.Add("1", 1);
    ShippingCalculator calculator(vipCustomer, cartItems);
    
    double result = calculator.Calculate(products, 50);
    
    ASSERT_EQ(0, result); // Free shipping for VIP customers
}

TEST_F(ShippingCalculatorTest, Calculate_WithMultipleItems_CalculatesCorrectWeight) {
    cartItems.Add("1", 2);
    cartItems.Add("2", 1);
    ShippingCalculator calculator(regularCustomer, cartItems);
    
    double result = calculator.Calculate(products, 80);
    
    ASSERT_EQ(5.4, result); // Base 5.0 + ((2 * 0.5) + (1 * 3.0)) * 0.1 = 5.0 + 0.4 = 5.4
}

// DiscountCalculator Tests
class DiscountCalculatorTest : public ::testing::Test {
protected:
    DiscountCalculator calculator;
};

TEST_F(DiscountCalculatorTest, CalculateDiscount_WithValidSave10Code_ReturnsCorrectAmount) {
    // TODO: Apply discount code "SAVE10"
    // TODO: Calculate discount for subtotal of 100
    // TODO: Assert the discount equals 10
    calculator.ApplyDiscountCode("SAVE10");
    auto result  = calculator.CalculateDiscount(100.0);
    ASSERT_EQ(10, result);
}

TEST_F(DiscountCalculatorTest, CalculateDiscount_WithValidSummer20Code_ReturnsCorrectAmount) {
    // TODO: Apply discount code "SUMMER20"
    // TODO: Calculate discount for subtotal of 100
    // TODO: Assert the discount equals 20
    
     calculator.ApplyDiscountCode("SUMMER20");
    auto result  = calculator.CalculateDiscount(100.0);
    ASSERT_EQ(20, result);
}

TEST_F(DiscountCalculatorTest, CalculateDiscount_WithValidVip15Code_ReturnsCorrectAmount) {
    // TODO: Apply discount code "VIP15"
    // TODO: Calculate discount for subtotal of 100
    // TODO: Assert the discount equals 15
     calculator.ApplyDiscountCode("VIP15");
    auto result  = calculator.CalculateDiscount(100.0);
    ASSERT_EQ(15, result);
}

TEST_F(DiscountCalculatorTest, CalculateDiscount_WithValidCodeDifferentSubtotal_ReturnsCorrectAmount) {
    // TODO: Apply discount code "SAVE10"
    // TODO: Calculate discount for subtotal of 200
    // TODO: Assert the discount equals 20
     calculator.ApplyDiscountCode("SAVE10");
    auto result  = calculator.CalculateDiscount(200.0);
    ASSERT_EQ(20, result);
}

TEST_F(DiscountCalculatorTest, CalculateDiscount_WithNoCode_ReturnsZero) {
    // TODO: Calculate discount for subtotal of 100 without applying any code
    // TODO: Assert the discount equals 0
    auto result  = calculator.CalculateDiscount(100.0);
    ASSERT_EQ(0, result);
}

TEST_F(DiscountCalculatorTest, ApplyDiscountCode_WithInvalidCode_ThrowsArgumentException) {
    // TODO: Assert that ApplyDiscountCode("INVALID") throws std::invalid_argument
    
    ASSERT_THROW(calculator.ApplyDiscountCode("INVALID"),  std::invalid_argument);
}

TEST_F(DiscountCalculatorTest, ApplyDiscountCode_WithLowercaseCode_ThrowsArgumentException) {
    ASSERT_THROW(calculator.ApplyDiscountCode("save10"),  std::invalid_argument);
    // TODO: Assert that ApplyDiscountCode("save10") throws std::invalid_argument
}

TEST_F(DiscountCalculatorTest, ApplyDiscountCode_WithRandomCode_ThrowsArgumentException) {
    ASSERT_THROW(calculator.ApplyDiscountCode("TEST123"),  std::invalid_argument);
    // TODO: Assert that ApplyDiscountCode("TEST123") throws std::invalid_argument
}

// PriceCalculator Tests
class PriceCalculatorTest : public ::testing::Test {
protected:
    Customer regularCustomer{"1", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::Regular};
    Customer premiumCustomer{"2", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::Premium};
    Customer vipCustomer{"3", "Test Customer", "test@test.com", "123 Main St", 0, PriceLevel::VIP};
    
    std::vector<Product> products{
        {"1", "Product 1", 100, 1.0, "general", true},
        {"2", "Product 2", 200, 2.0, "general", true}
    };
    
    CartItemCollection cartItems;

    void SetUp() override {
        cartItems.Clear();
    }
};

TEST_F(PriceCalculatorTest, CalculateItemPrice_WithRegularCustomer_ReturnsOriginalPrice) {
    // TODO: Create PriceCalculator with regularCustomer and cartItems
    // TODO: Create a product with price 100
    // TODO: Calculate item price for the product
    // TODO: Assert the result equals 100
    PriceCalculator calculator(regularCustomer, cartItems);
    Product product{"1", "Product", 100, 1.0, "general", true};
    auto result = calculator.CalculateItemPrice(product);
    ASSERT_EQ(100, result);
}

TEST_F(PriceCalculatorTest, CalculateItemPrice_WithPremiumCustomer_AppliesDiscount) {
    // TODO: Create PriceCalculator with premiumCustomer and cartItems
    // TODO: Create a product with price 100
    // TODO: Calculate item price for the product
    // TODO: Assert the result equals 90
    
    PriceCalculator calculator(premiumCustomer, cartItems);
    Product product{"1", "Product", 100, 1.0, "general", true};
    auto result = calculator.CalculateItemPrice(product);
    ASSERT_EQ(90, result);
}

TEST_F(PriceCalculatorTest, CalculateItemPrice_WithVipCustomer_AppliesDiscount) {
    // TODO: Create PriceCalculator with vipCustomer and cartItems
    // TODO: Create a product with price 100
    // TODO: Calculate item price for the product
    // TODO: Assert the result equals 85
    PriceCalculator calculator(vipCustomer, cartItems);
    Product product{"1", "Product", 100, 1.0, "general", true};
    auto result = calculator.CalculateItemPrice(product);
    ASSERT_EQ(85, result);
}

TEST_F(PriceCalculatorTest, CalculateSubtotal_WithMultipleItems_ReturnsCorrectTotal) {
    // TODO: Add item "1" with quantity 2 to cartItems
    // TODO: Add item "2" with quantity 1 to cartItems
    // TODO: Create PriceCalculator with regularCustomer and cartItems
    // TODO: Calculate subtotal for products
    // TODO: Assert the result equals 400 (100*2 + 200*1)
    cartItems.Add("1", 2);
    cartItems.Add("2", 1);
    PriceCalculator calculator(regularCustomer, cartItems);
    auto result = calculator.CalculateSubtotal(products);
    ASSERT_EQ(400, result);
}

TEST_F(PriceCalculatorTest, CalculateSubtotal_WithNonExistentProduct_IgnoresProduct) {
    // TODO: Add item "1" with quantity 1 to cartItems
    // TODO: Add item "999" with quantity 1 to cartItems (non-existent product)
    // TODO: Create PriceCalculator with regularCustomer and cartItems
    // TODO: Calculate subtotal for products
    // TODO: Assert the result equals 100
    
    cartItems.Add("1", 1);
    cartItems.Add("999", 1);
    PriceCalculator calculator(regularCustomer, cartItems);
    auto result = calculator.CalculateSubtotal(products);
    ASSERT_EQ(100, result);
}

TEST_F(PriceCalculatorTest, CalculateTax_WithHundredSubtotal_ReturnsTen) {
   
    PriceCalculator calculator(regularCustomer, cartItems);
    auto result = calculator.CalculateTax(100);
    ASSERT_EQ(10, result);
}

TEST_F(PriceCalculatorTest, CalculateTax_WithTwoHundredSubtotal_ReturnsTwenty) {
   
    PriceCalculator calculator(regularCustomer, cartItems);
    auto result = calculator.CalculateTax(200);
    ASSERT_EQ(20, result);
}

TEST_F(PriceCalculatorTest, CalculateTax_WithZeroSubtotal_ReturnsZero) {
   
    PriceCalculator calculator(regularCustomer, cartItems);
    auto result = calculator.CalculateTax(0);
    ASSERT_EQ(0, result);
}