#ifndef MAIN_HPP_
#define MAIN_HPP_

#include <string>
#include <vector>
#include <unordered_map>

enum class PriceLevel {
    Regular,
    Premium,
    VIP
};

class Product {
public:
    std::string Id;
    std::string Name;
    double Price;
    double Weight;
    std::string Category;
    bool InStock;

    Product(const std::string& id, const std::string& name, double price, double weight,
            const std::string& category, bool inStock)
        : Id(id), Name(name), Price(price), Weight(weight), Category(category), InStock(inStock) {}
};

class Customer {
public:
    std::string Id;
    std::string Name;
    std::string Email;
    std::string Address;
    int LoyaltyPoints;
    PriceLevel CustomerPriceLevel;

    Customer(const std::string& id, const std::string& name, const std::string& email,
             const std::string& address, int loyaltyPoints, PriceLevel priceLevel)
        : Id(id), Name(name), Email(email), Address(address), LoyaltyPoints(loyaltyPoints),
          CustomerPriceLevel(priceLevel) {}
};

class CartItem {
public:
    std::string ProductId;
    int Quantity;

    CartItem() = default;
    
    CartItem(const std::string& productId, int quantity)
        : ProductId(productId), Quantity(quantity) {}
};

class CartItemCollection {
public:
    CartItemCollection() = default;
    void Add(const std::string& productId, int quantity);
    void Update(const std::string& productId, int quantity);
    void Remove(const std::string& productId);
    void Clear();
    std::vector<CartItem> GetAll() const;
private:
    std::unordered_map<std::string, CartItem> items;
};

class PriceCalculator {
public:
    PriceCalculator(const Customer& customer, const CartItemCollection& items);
    double CalculateItemPrice(const Product& product) const;
    double CalculateSubtotal(const std::vector<Product>& products) const;
    double CalculateTax(double subtotal) const;

private:
    const Customer& customer;
    const CartItemCollection& items;
};

class DiscountCalculator {
public:
    DiscountCalculator();
    void ApplyDiscountCode(const std::string& code);
    double CalculateDiscount(double subtotal) const;

private:
    std::string discountCode;
    const std::unordered_map<std::string, double> DISCOUNT_RATES = {
        {"SAVE10", 0.1},
        {"SUMMER20", 0.2},
        {"VIP15", 0.15}
    };
};

class ShippingCalculator {
public:
    ShippingCalculator(const Customer& customer, const CartItemCollection& items);
    double Calculate(const std::vector<Product>& products, double subtotal) const;

private:
    const Customer& customer;
    const CartItemCollection& items;
    static constexpr double BASE_RATE = 5.0;
    static constexpr double WEIGHT_RATE = 0.1;
};

class LoyaltyPointsCalculator {
public:
    LoyaltyPointsCalculator(const Customer& customer, const CartItemCollection& items);
    int Calculate(const std::vector<Product>& products, double subtotal) const;

private:
    const Customer& customer;
    const CartItemCollection& items;
};

struct OrderSummary {
    double Subtotal;
    double Tax;
    double Discount;
    double ShippingCost;
    double Total;
    int LoyaltyPoints;
};

class ShoppingCart {
public:
    ShoppingCart(const Customer& customer);
    void AddItem(const Product& product, int quantity);
    void RemoveItem(const std::string& productId);
    void UpdateQuantity(const std::string& productId, int quantity);
    void ApplyDiscountCode(const std::string& code);
    double CalculateShippingCost(const std::vector<Product>& products) const;
    int CalculateLoyaltyPoints(const std::vector<Product>& products) const;
    OrderSummary GetOrderSummary(const std::vector<Product>& products) const;

private:
    CartItemCollection items;
    Customer customer;
    PriceCalculator priceCalculator;
    DiscountCalculator discountCalculator;
    ShippingCalculator shippingCalculator;
    LoyaltyPointsCalculator loyaltyPointsCalculator;
};

#endif  // MAIN_HPP_